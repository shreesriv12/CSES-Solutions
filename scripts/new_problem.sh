#!/usr/bin/env bash
# Scaffold a new CSES problem folder from the template.
#
# Usage:
#   ./scripts/new_problem.sh <category> "<Problem Name>" <cses-problem-id>
#
# Example:
#   ./scripts/new_problem.sh sorting-and-searching "Restaurant Customers" 1619
#
# Valid categories:
#   introductory-problems, sorting-and-searching, dynamic-programming,
#   graph-algorithms, range-queries, tree-algorithms, mathematics,
#   string-algorithms, geometry, advanced-techniques

set -euo pipefail

if [ "$#" -ne 3 ]; then
    echo "Usage: $0 <category> \"<Problem Name>\" <cses-problem-id>"
    exit 1
fi

CATEGORY="$1"
PROBLEM_NAME="$2"
PROBLEM_ID="$3"

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CATEGORY_DIR="$ROOT_DIR/categories/$CATEGORY"

if [ ! -d "$CATEGORY_DIR" ]; then
    echo "Error: category '$CATEGORY' does not exist under categories/."
    exit 1
fi

# kebab-case slug from the problem name
SLUG=$(echo "$PROBLEM_NAME" | tr '[:upper:]' '[:lower:]' | sed -E 's/[^a-z0-9]+/-/g; s/^-+|-+$//g')

PROBLEM_DIR="$CATEGORY_DIR/$SLUG"

if [ -d "$PROBLEM_DIR" ]; then
    echo "Error: $PROBLEM_DIR already exists."
    exit 1
fi

mkdir -p "$PROBLEM_DIR"

# solution.cpp from template
sed \
    -e "s/<Problem Name>/$PROBLEM_NAME/g" \
    -e "s/<problem-id>/$PROBLEM_ID/g" \
    "$ROOT_DIR/template/solution.cpp" > "$PROBLEM_DIR/solution.cpp"

# README.md from template
sed \
    -e "s/<Problem Name>/$PROBLEM_NAME/g" \
    -e "s/<problem-id>/$PROBLEM_ID/g" \
    -e "s/<category>/$CATEGORY/g" \
    "$ROOT_DIR/template/README.md" > "$PROBLEM_DIR/README.md"

echo "Created:"
echo "  $PROBLEM_DIR/solution.cpp"
echo "  $PROBLEM_DIR/README.md"
echo ""
echo "Don't forget to:"
echo "  1. Add a row for it in categories/$CATEGORY/README.md"
echo "  2. Bump the 'Solved' count in the root README.md once it's AC"
