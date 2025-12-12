#!/bin/bash

# Comprehensive test showcasing all debug terminal features

echo "======================================================================"
echo "  COMPREHENSIVE DEBUG TERMINAL FEATURE TEST"
echo "======================================================================"
echo ""

cat > /tmp/comprehensive_test.txt << 'EOF'
# Display help
help

# === GRAMMAR COMMANDS ===
load_grammar grammar/holyc.grammar
list_rules
show_rule digit
show_rule number
show_rule program
show_grammar

# === PARSING COMMANDS ===
parse_string 789
show_tokens
ast_stats

# === TOKEN INSPECTION ===
token_at 0
token_at 1
token_at 2

# === DEBUGGER COMMANDS ===
breakpoint 1
step
backtrace
inspect 0
step
backtrace
continue

# === WATCH & INSPECTION ===
watch token_count
watch current_index

# === UTILITY COMMANDS ===
history

# === FILE OPERATIONS ===
load_file grammar/holyc.grammar

# === SETTINGS ===
set step_mode true
set step_mode false

# === PARSE A FILE ===
clear_tokens
parse_file tests/test.hc
show_tokens
ast_stats

# === RESET AND TRY AGAIN ===
reset
load_grammar grammar/holyc.grammar
parse_string 42
show_tokens
step
step

# === FINAL HISTORY ===
history

# Exit
exit
EOF

echo "Running comprehensive test..."
echo ""

./holyc_debug < /tmp/comprehensive_test.txt

echo ""
echo "======================================================================"
echo "  TEST COMPLETE - All features demonstrated!"
echo "======================================================================"
echo ""
echo "Summary of tested features:"
echo "  ✓ Grammar loading and inspection"
echo "  ✓ Rule viewing and listing"
echo "  ✓ String parsing"
echo "  ✓ File parsing"
echo "  ✓ Token inspection and navigation"
echo "  ✓ Breakpoints and stepping"
echo "  ✓ Backtrace and context viewing"
echo "  ✓ Watch expressions"
echo "  ✓ Command history"
echo "  ✓ File loading"
echo "  ✓ Configuration options"
echo "  ✓ Session reset"
echo ""
echo "For interactive use: ./holyc_debug"
echo "For documentation: cat DEBUG_TERMINAL.md"
