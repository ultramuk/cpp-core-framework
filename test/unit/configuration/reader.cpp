/**
 * @file reader.cpp
 * @brief Unit tests for the configuration::Reader class.
 */
#include "core/configuration/reader.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <random>
#include <string>

#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "core/filesystem/path.hpp"

namespace {

// Helper function to generate random strings
std::string GenerateRandomString(size_t length) {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  static std::uniform_int_distribution<> dis('a', 'z');

  std::string result;
  result.reserve(length);
  for (size_t i = 0; i < length; ++i) {
    result += static_cast<char>(dis(gen));
  }
  return result;
}

// Helper function to generate random port numbers
int GenerateRandomPort() {
  static std::random_device rd;
  static std::mt19937 gen(rd());
  static std::uniform_int_distribution<> dis(1024, 65535);
  return dis(gen);
}

// Helper function to generate random hostnames
std::string GenerateRandomHostname() {
  const auto subdomain = GenerateRandomString(5);
  const auto domain = GenerateRandomString(3);
  return subdomain + "." + domain + ".com";
}

}  // namespace

struct TemporaryFileFixture {
  const std::string TempFilename;
  const core::filesystem::Path Path;

  TemporaryFileFixture()
      : TempFilename("temp_test_file_" + std::to_string(rand()) + ".yaml"),
        Path(TempFilename) {}

  // Create a file with specified content.
  void CreateFileWithContent(const std::string& content) const {
    std::ofstream temp_file(TempFilename);
    temp_file << content;
    temp_file.close();
  }

  ~TemporaryFileFixture() { std::remove(TempFilename.c_str()); }
};

TEST_CASE("Reader File Loading", "[reader]") {
  SECTION("Should report file not found for a non-existent file") {
    // Arrange
    const core::filesystem::Path NonExistentPath("non_existent_file.yaml");

    // Act
    const auto Reader =
        core::configuration::Reader::LoadFromFile(NonExistentPath);

    // Assert
    REQUIRE_FALSE(Reader);
    REQUIRE(Reader.GetError() ==
            core::configuration::Reader::Error::kFileNotFound);
  }

  SECTION("Should report invalid format for a malformed YAML file") {
    // Arrange
    const TemporaryFileFixture Fixture;
    Fixture.CreateFileWithContent("key: value: another_value");  // Invalid YAML

    // Act
    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);

    // Assert
    REQUIRE_FALSE(Reader);
    REQUIRE(Reader.GetError() ==
            core::configuration::Reader::Error::kInvalidYamlFormat);
  }

  SECTION("Should load a valid YAML file successfully") {
    // Arrange
    const TemporaryFileFixture Fixture;
    Fixture.CreateFileWithContent("key: value");

    // Act
    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);

    // Assert
    REQUIRE(Reader);
    REQUIRE(Reader.GetError() == core::configuration::Reader::Error::kSuccess);
  }
}

TEST_CASE("Reader Value and Node Reading", "[reader]") {
  SECTION("Should read a string value from a valid key") {
    // Arrange
    const auto hostname = GenerateRandomHostname();
    const auto port = GenerateRandomPort();
    const TemporaryFileFixture Fixture;
    const auto yaml_content =
        "database:\n  host: " + hostname + "\n  port: " + std::to_string(port);
    Fixture.CreateFileWithContent(yaml_content);
    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);  // Ensure the reader is valid before testing Read

    // Act
    const auto Host = Reader.Read<std::string>("database.host");

    // Assert
    REQUIRE(Host.has_value());
    REQUIRE(*Host == hostname);
  }

  SECTION("Should get a valid sub-node reader") {
    // Arrange
    const auto hostname = GenerateRandomHostname();
    const auto port = GenerateRandomPort();
    const TemporaryFileFixture Fixture;
    const auto yaml_content =
        "database:\n  host: " + hostname + "\n  port: " + std::to_string(port);
    Fixture.CreateFileWithContent(yaml_content);
    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    // Act
    const auto DbNodeReader = Reader.GetNode("database");

    // Assert
    REQUIRE(DbNodeReader);
    const auto Host = DbNodeReader.Read<std::string>("host");
    REQUIRE(Host.has_value());
    REQUIRE(*Host == hostname);
  }

  SECTION("Should get an invalid sub-node reader for a non-existent key") {
    // Arrange
    const auto hostname = GenerateRandomHostname();
    const auto non_existent_key = GenerateRandomString(10);
    const TemporaryFileFixture Fixture;
    const auto yaml_content = "database:\n  host: " + hostname;
    Fixture.CreateFileWithContent(yaml_content);
    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    // Act
    const auto InvalidNodeReader = Reader.GetNode(non_existent_key);

    // Assert
    REQUIRE_FALSE(InvalidNodeReader);
    REQUIRE(InvalidNodeReader.GetError() ==
            core::configuration::Reader::Error::kKeyNotFound);
  }

  SECTION("Should return nullopt for various invalid Read scenarios") {
    // Arrange
    const auto hostname = GenerateRandomHostname();
    const auto port = GenerateRandomPort();
    const auto non_existent_key = GenerateRandomString(8);
    const auto non_existent_file = GenerateRandomString(12) + ".yaml";
    const TemporaryFileFixture Fixture;
    const auto yaml_content =
        "database:\n  host: " + hostname + "\n  port: " + std::to_string(port);
    Fixture.CreateFileWithContent(yaml_content);
    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    // Act & Assert

    // 1. Non-existent key
    const auto NonExistent =
        Reader.Read<std::string>("database." + non_existent_key);
    REQUIRE_FALSE(NonExistent.has_value());

    // 2. Type mismatch
    const auto TypeMismatch = Reader.Read<std::int64_t>("database.host");
    REQUIRE_FALSE(TypeMismatch.has_value());

    // 3. Reading from an invalid reader
    const auto InvalidReader = core::configuration::Reader::LoadFromFile(
        core::filesystem::Path(non_existent_file));
    REQUIRE_FALSE(InvalidReader);
    const auto ReadFromInvalid = InvalidReader.Read<std::string>("any.key");
    REQUIRE_FALSE(ReadFromInvalid.has_value());
  }

  SECTION("Should get an invalid node when getting from an invalid reader") {
    // Arrange
    const auto InvalidReader = core::configuration::Reader::LoadFromFile(
        core::filesystem::Path("non_existent_file.yaml"));
    REQUIRE_FALSE(InvalidReader);

    // Act
    const auto NodeFromInvalid = InvalidReader.GetNode("any.key");

    // Assert
    REQUIRE_FALSE(NodeFromInvalid);
    REQUIRE(NodeFromInvalid.GetError() ==
            core::configuration::Reader::Error::kKeyNotFound);
  }

  SECTION("Should fail to read from a nested key if parent is not a map") {
    // Arrange
    const TemporaryFileFixture Fixture;
    Fixture.CreateFileWithContent("top_level: a_string_value");
    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    // Act
    const auto Value = Reader.Read<std::string>("top_level.nested_key");

    // Assert
    REQUIRE_FALSE(Value.has_value());
  }
}

TEST_CASE("Reader Move Semantics", "[reader]") {
  SECTION("Should correctly move construct a reader") {
    // Arrange
    const auto key = GenerateRandomString(6);
    const auto value = GenerateRandomString(10);
    const TemporaryFileFixture Fixture;
    const auto yaml_content = key + ": " + value;
    Fixture.CreateFileWithContent(yaml_content);
    auto reader1 = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(reader1);

    // Act
    auto reader2 = std::move(reader1);

    // Assert
    REQUIRE(reader2);
    REQUIRE(reader2.GetError() == core::configuration::Reader::Error::kSuccess);
    const auto Value = reader2.Read<std::string>(key);
    REQUIRE(Value.has_value());
    REQUIRE(*Value == value);
  }

  SECTION("Should correctly move assign a reader") {
    // Arrange
    const TemporaryFileFixture Fixture1;
    Fixture1.CreateFileWithContent("key1: value1");
    auto reader1 = core::configuration::Reader::LoadFromFile(Fixture1.Path);
    REQUIRE(reader1);

    const TemporaryFileFixture Fixture2;
    Fixture2.CreateFileWithContent("key2: value2");
    auto reader2 = core::configuration::Reader::LoadFromFile(Fixture2.Path);
    REQUIRE(reader2);

    // Act
    reader2 = std::move(reader1);

    // Assert
    REQUIRE(reader2);
    REQUIRE(reader2.GetError() == core::configuration::Reader::Error::kSuccess);
    const auto Value = reader2.Read<std::string>("key1");
    REQUIRE(Value.has_value());
    REQUIRE(*Value == "value1");

    // Check that reading the old key from the moved-to reader fails
    const auto OldValue = reader2.Read<std::string>("key2");
    REQUIRE_FALSE(OldValue.has_value());
  }

  SECTION("A moved-from reader should be invalid and return errors") {
    // Arrange
    const TemporaryFileFixture Fixture;
    Fixture.CreateFileWithContent("key: value");
    auto reader1 = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(reader1);

    // Act
    auto reader2 = std::move(reader1);
    REQUIRE(reader2);  // Ensure move happened

    // Assert on the moved-from reader (reader1)
    REQUIRE_FALSE(reader1);
    REQUIRE(reader1.GetError() ==
            core::configuration::Reader::Error::kKeyNotFound);

    const auto ReadFromMoved = reader1.Read<std::string>("any_key");
    REQUIRE_FALSE(ReadFromMoved.has_value());

    const auto NodeFromMoved = reader1.GetNode("any_key");
    REQUIRE_FALSE(NodeFromMoved);
    REQUIRE(NodeFromMoved.GetError() ==
            core::configuration::Reader::Error::kKeyNotFound);
  }
}

// Data-driven test using random values for better coverage
TEST_CASE("Reader handles various random data types correctly",
          "[reader][data-driven]") {
  // Generate different types of test data
  auto test_type = GENERATE("string_value", "integer_value", "boolean_true",
                            "boolean_false");

  const TemporaryFileFixture Fixture;
  const auto key_name = GenerateRandomString(6);

  // Setup test data based on type
  std::string yaml_content;
  if (std::string(test_type) == "string_value") {
    const auto random_value = GenerateRandomString(10);
    yaml_content = key_name + ": " + random_value;
    Fixture.CreateFileWithContent(yaml_content);

    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    const auto result = Reader.Read<std::string>(key_name);
    REQUIRE(result.has_value());
    REQUIRE(*result == random_value);
  } else if (std::string(test_type) == "integer_value") {
    const auto random_port = GenerateRandomPort();
    yaml_content = key_name + ": " + std::to_string(random_port);
    Fixture.CreateFileWithContent(yaml_content);

    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    const auto result = Reader.Read<std::int64_t>(key_name);
    REQUIRE(result.has_value());
    REQUIRE(*result == random_port);
  } else if (std::string(test_type) == "boolean_true") {
    yaml_content = key_name + ": true";
    Fixture.CreateFileWithContent(yaml_content);

    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    const auto result = Reader.Read<bool>(key_name);
    REQUIRE(result.has_value());
    REQUIRE(*result == true);
  } else {  // boolean_false
    yaml_content = key_name + ": false";
    Fixture.CreateFileWithContent(yaml_content);

    const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
    REQUIRE(Reader);

    const auto result = Reader.Read<bool>(key_name);
    REQUIRE(result.has_value());
    REQUIRE(*result == false);
  }
}

// Test with random nested structures
TEST_CASE("Reader handles random nested YAML structures", "[reader][nested]") {
  const auto section_name = GenerateRandomString(8);
  const auto subsection_name = GenerateRandomString(6);
  const auto key_name = GenerateRandomString(5);
  const auto hostname = GenerateRandomHostname();
  const auto port = GenerateRandomPort();

  const TemporaryFileFixture Fixture;
  const auto yaml_content = section_name + ":\n  " + subsection_name +
                            ":\n    " + key_name + ": " + hostname +
                            "\n    port: " + std::to_string(port);

  Fixture.CreateFileWithContent(yaml_content);
  const auto Reader = core::configuration::Reader::LoadFromFile(Fixture.Path);
  REQUIRE(Reader);

  // Test nested key access
  const auto nested_key = section_name + "." + subsection_name + "." + key_name;
  const auto port_key = section_name + "." + subsection_name + ".port";

  const auto hostname_result = Reader.Read<std::string>(nested_key);
  REQUIRE(hostname_result.has_value());
  REQUIRE(*hostname_result == hostname);

  const auto port_result = Reader.Read<std::int64_t>(port_key);
  REQUIRE(port_result.has_value());
  REQUIRE(*port_result == port);
}
