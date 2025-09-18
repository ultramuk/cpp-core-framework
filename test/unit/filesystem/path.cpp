/**
 * @file path.cpp
 * @brief Unit tests for the Path class.
 */
#include "core/filesystem/path.hpp"

#include <string>

#include "catch2/catch_test_macros.hpp"

TEST_CASE("Path should be constructible from a string",
          "[core][filesystem][path]") {
  // Arrange
  const std::string PathString = "/usr/local/bin";

  // Act
  const core::filesystem::Path Path(PathString);

  // Assert
  REQUIRE(Path.ConvertToString() == PathString);
}

TEST_CASE("Path concatenation should correctly join paths",
          "[core][filesystem][path]") {
  // Arrange
  const core::filesystem::Path BasePath("/home/user");
  const core::filesystem::Path DataDir("data");
  const core::filesystem::Path BasePathWithSlash("/home/user/");
  const core::filesystem::Path EmptyPath("");

  // Act
  const core::filesystem::Path Result1 = BasePath / DataDir;
  const core::filesystem::Path Result2 = BasePath / EmptyPath;
  const core::filesystem::Path Result3 = BasePathWithSlash / DataDir;

  // Assert
  REQUIRE(Result1.ConvertToString() == "/home/user/data");
  REQUIRE(Result2.ConvertToString() == "/home/user/");
  REQUIRE(Result3.ConvertToString() == "/home/user/data");
}

TEST_CASE("GetFilename should extract the correct filename",
          "[core][filesystem][path]") {
  // Arrange
  const core::filesystem::Path FilePath("/path/to/some/file.txt");
  const core::filesystem::Path DirPath("/path/to/some/directory/");
  const core::filesystem::Path RootPath("/");
  const core::filesystem::Path JustFilename("file.txt");
  const core::filesystem::Path EmptyPath("");

  // Act & Assert
  REQUIRE(FilePath.GetFilename().ConvertToString() == "file.txt");
  REQUIRE(DirPath.GetFilename().ConvertToString().empty());
  REQUIRE(RootPath.GetFilename().ConvertToString().empty());
  REQUIRE(JustFilename.GetFilename().ConvertToString() == "file.txt");
  REQUIRE(EmptyPath.GetFilename().ConvertToString().empty());
}

TEST_CASE("GetExtension should extract the correct extension",
          "[core][filesystem][path]") {
  // Arrange
  const core::filesystem::Path PathWithDoubleExtension(
      "/path/to/archive.tar.gz");
  const core::filesystem::Path PathWithoutExtension("file_without_extension");
  const core::filesystem::Path Dotfile(".dotfile");
  const core::filesystem::Path FileWithDotInName("my.document.txt");

  // Act & Assert
  REQUIRE(PathWithDoubleExtension.GetExtension() == ".gz");
  REQUIRE(PathWithoutExtension.GetExtension().empty());
  REQUIRE(Dotfile.GetExtension().empty());
  REQUIRE(FileWithDotInName.GetExtension() == ".txt");
}

TEST_CASE("Path should handle edge cases for filesystem components",
          "[core][filesystem][path]") {
  SECTION("GetFilename should handle special directory names") {
    // Arrange
    const core::filesystem::Path CurrentDir(".");
    const core::filesystem::Path ParentDir("..");

    // Act
    const auto CurrentFilename = CurrentDir.GetFilename();
    const auto ParentFilename = ParentDir.GetFilename();

    // Assert
    REQUIRE(CurrentFilename.ConvertToString() == ".");
    REQUIRE(ParentFilename.ConvertToString() == "..");
  }

  SECTION("GetExtension should handle filenames ending with a dot") {
    // Arrange
    const core::filesystem::Path FileEndingWithDot("file.");
    const core::filesystem::Path DotFile(".");

    // Act
    const auto Extension1 = FileEndingWithDot.GetExtension();
    const auto Extension2 = DotFile.GetExtension();

    // Assert
    REQUIRE(Extension1 == ".");
    REQUIRE(Extension2 == "");
  }

  SECTION("Operator/ should handle absolute paths correctly") {
    // Arrange
    const core::filesystem::Path Base("/base/dir");
    const core::filesystem::Path AbsoluteAppend("/abs/path");

    // Act
    const auto Result = Base / AbsoluteAppend;

    // Assert
    REQUIRE(Result.ConvertToString() == "/abs/path");
  }
}
