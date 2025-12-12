#!/bin/bash

# Test script for the debug terminal
# Demonstrates all the available commands

echo "=== Testing Debug Terminal ==="
echo ""

# Create a test input file with commands
cat > /tmp/debug_commands.txt << 'EOF'
help
load_grammar grammar/holyc.grammar
show_grammar
list_rules
show_rule program
parse_file tests/test.hc
show_tokens
token_at 0
ast_stats
breakpoint 2
step
step
backtrace
inspect 0
continue
history
reset
exit
EOF

echo "Running debug terminal with test commands..."
echo ""

./holyc_debug < /tmp/debug_commands.txt

echo ""
echo "=== Test Complete ==="
