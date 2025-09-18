#!/bin/sh
set -e

. "$(dirname "$0")/common.sh"

ensure_executable_exists "$1" "clang-format"
clang_format_exe="$1"
shift

check_only=false
[ "$1" = "--check" ] && {
  check_only=true
  shift
}

ensure_files_exist $#
files_to_check="$@"

format_file() {
  local file="$1"
  local needs_formatting=false

  if [ "$check_only" = true ]; then
    if ! "$clang_format_exe" --dry-run --Werror "$file" >/dev/null 2>&1; then
      printf "%b✗ %s needs formatting%b\n" "$COLOR_YELLOW" "$file" "$COLOR_RESET"
      needs_formatting=true
    else
      printf "%b✓ %s is correctly formatted%b\n" "$COLOR_GREEN" "$file" "$COLOR_RESET"
    fi
  else
    "$clang_format_exe" -i "$file"
    if ! git diff --quiet -- "$file"; then
      printf "\n%b--- Formatting applied to: %s ---%b\n" "$COLOR_YELLOW" "$file" "$COLOR_RESET"
      git --no-pager diff --no-prefix "$file" | sed '/^diff --git/d; /^index/d'
      printf "%b----------------------------------------------------%b\n" "$COLOR_YELLOW" "$COLOR_RESET"
      needs_formatting=true
    fi
  fi

  echo "$needs_formatting"
}

print_summary() {
  local total_count="$1"
  local modified_count="$2"
  local modified_files="$3"

  print_summary_header "Clang-Format Summary"
  printf " Total files checked: %s\n" "$total_count"

  if [ "$check_only" = true ]; then
    printf " Files needing formatting: %s\n" "$modified_count"
    [ "$modified_count" -gt 0 ] && {
      printf " Files that need formatting:\n"
      print_file_list "$modified_files"
      printf "\n%bSome files need formatting. Run format-fix to apply changes.%b\n" "$COLOR_YELLOW" "$COLOR_RESET"
    } || printf "%bAll files are correctly formatted!%b\n" "$COLOR_GREEN" "$COLOR_RESET"
  else
    printf " Files auto-formatted: %s\n" "$modified_count"
    [ "$modified_count" -gt 0 ] && {
      printf " Modified files list:\n"
      print_file_list "$modified_files"
      printf "\n%bNOTE: Formatting changes have been applied. Please review and commit them.%b\n" "$COLOR_YELLOW" "$COLOR_RESET"
    } || printf "%bAll files are correctly formatted!%b\n" "$COLOR_GREEN" "$COLOR_RESET"
  fi
  print_summary_footer
}

main() {
  [ "$check_only" = true ] &&
    printf "%bChecking C++ code formatting...%b\n" "$COLOR_CYAN" "$COLOR_RESET" ||
    printf "%bRunning C++ code formatter...%b\n" "$COLOR_CYAN" "$COLOR_RESET"

  stage_git_changes

  modified_files=""
  modified_count=0
  total_count=0

  for file in $files_to_check; do
    total_count=$((total_count + 1))

    # Create temporary file for result
    result_file=$(mktemp)

    # Run format_file with output visible and result captured
    format_file "$file" >"$result_file"

    # Show all output except the last line
    total_lines=$(wc -l <"$result_file")
    if [ "$total_lines" -gt 1 ]; then
      head -n $((total_lines - 1)) "$result_file"
    fi

    # Get the result from the last line
    needs_formatting=$(tail -1 "$result_file")
    rm -f "$result_file"

    [ "$needs_formatting" = "true" ] && {
      modified_count=$((modified_count + 1))
      modified_files="${modified_files}\n  - ${file}"
    }
  done

  print_summary "$total_count" "$modified_count" "$modified_files"
  restore_git_index

  [ "$check_only" = true ] && [ "$modified_count" -gt 0 ] && exit 1
  exit 0
}

main
