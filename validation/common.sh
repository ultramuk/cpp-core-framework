#!/bin/sh

readonly COLOR_RESET='\x1b[0m'
readonly COLOR_GREEN='\x1b[32m'
readonly COLOR_YELLOW='\x1b[33m'
readonly COLOR_CYAN='\x1b[36m'
readonly COLOR_RED='\x1b[31m'
readonly COLOR_GRAY='\x1b[90m'

stage_git_changes() {
  git add .
}

restore_git_index() {
  printf "\n%bRestoring git index...%b\n" "$COLOR_GRAY" "$COLOR_RESET"
  git reset >/dev/null
}

ensure_executable_exists() {
  [ -n "$1" ] || {
    printf "Error: %s path not provided.\n" "$2" >&2
    exit 1
  }
}

ensure_files_exist() {
  [ "$1" -gt 0 ] || {
    printf "No C++ files to check. Exiting.\n"
    exit 0
  }
}

print_summary_header() {
  printf "\n%b=====================================%b\n" "$COLOR_GREEN" "$COLOR_RESET"
  printf "%b      %s       %b\n" "$COLOR_GREEN" "$1" "$COLOR_RESET"
  printf "%b=====================================%b\n" "$COLOR_GREEN" "$COLOR_RESET"
}

print_summary_footer() {
  printf "%b=====================================%b\n\n" "$COLOR_GREEN" "$COLOR_RESET"
}

print_file_list() {
  printf "%b%s%b\n" "$COLOR_YELLOW" "$1" "$COLOR_RESET"
}