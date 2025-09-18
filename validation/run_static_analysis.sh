#!/bin/sh
set +e

. "$(dirname "$0")/common.sh"

ensure_executable_exists "$1" "clang-tidy"
clang_tidy_exe="$1"
shift

[ -z "$1" ] && {
  printf "Error: Build path (containing compile_commands.json) not provided.\n" >&2
  exit 1
}
build_path="$1"
shift

ensure_files_exist $#
files_to_check="$@"

project_root="$(cd "$(dirname "$0")"/.. && pwd)"
header_filter="^${project_root}/library/"
tidy_opts="--system-headers -header-filter=${header_filter} --config-file=${project_root}/.clang-tidy"

analyze_file() {
  local file="$1"
  local file_number="$2"
  local total_files="$3"

  printf "%b[%3s/%3s] Checking %s%b\n" "$COLOR_CYAN" "$file_number" "$total_files" "$file" "$COLOR_RESET"

  temp_output=$(mktemp)
  "$clang_tidy_exe" $tidy_opts -p "$build_path" "$file" >"$temp_output" 2>&1
  local exit_status=$?

  cat "$temp_output"
  rm -f "$temp_output"

  git add "$file"
  if ! git diff --quiet -- "$file"; then
    printf "%b--- Applied fixes in %s --- %b\n" "$COLOR_YELLOW" "$file" "$COLOR_RESET"
    git diff --color -- "$file"
    printf "%b----------------------------------------%b\n\n" "$COLOR_YELLOW" "$COLOR_RESET"
    echo "modified:$exit_status"
  else
    echo "unchanged:$exit_status"
  fi
}

print_summary() {
  local total_count="$1"
  local modified_count="$2"
  local modified_files="$3"

  print_summary_header "Clang-Tidy Summary"
  printf " Total files checked: %s\n" "$total_count"

  [ "$modified_count" -gt 0 ] && {
    printf " Files auto-fixed: %s\n" "$modified_count"
    printf " Fixed files list:\n"
    print_file_list "$modified_files"
    printf "\n%bNOTE: clang-tidy applied fixes. Please review and commit them.%b\n" "$COLOR_YELLOW" "$COLOR_RESET"
  } || printf "%bNo issues found that could be auto-fixed.%b\n" "$COLOR_GREEN" "$COLOR_RESET"

  print_summary_footer
}

main() {
  overall_status=0
  modified_files=""
  modified_count=0
  total_count=0
  total_files=$(echo "$files_to_check" | wc -w | tr -d ' ')

  for file in $files_to_check; do
    total_count=$((total_count + 1))

    # Create temporary file for result
    result_file=$(mktemp)

    # Run analyze_file with output visible and result captured
    analyze_file "$file" "$total_count" "$total_files" >"$result_file"

    # Show all output except the last line
    total_lines=$(wc -l <"$result_file")
    if [ "$total_lines" -gt 1 ]; then
      head -n $((total_lines - 1)) "$result_file"
    fi

    # Get the result from the last line
    result=$(tail -1 "$result_file")
    rm -f "$result_file"

    case "$result" in
    modified:*)
      modified_count=$((modified_count + 1))
      modified_files="${modified_files}\n  - ${file}"
      ;;
    esac

    exit_code="${result##*:}"
    [ "$exit_code" -ne 0 ] && overall_status=1
  done

  print_summary "$total_count" "$modified_count" "$modified_files"
  restore_git_index

  [ $overall_status -ne 0 ] && {
    printf "%bClang-tidy reported issues in one or more files.%b\n" "$COLOR_RED" "$COLOR_RESET"
    exit 1
  }

  exit 0
}

main
