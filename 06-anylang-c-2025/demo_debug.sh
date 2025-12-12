#!/bin/bash

# Interactive demo showing the debug terminal's capabilities

echo "=== AST & Grammar Debug Terminal Demo ==="
echo ""
echo "This demo shows how to use the debug terminal to:"
echo "  1. Load and inspect grammars"
echo "  2. Parse source files"
echo "  3. Debug token streams"
echo "  4. Set breakpoints and step through parsing"
echo ""

# Create a simple test commands file
cat > /tmp/simple_demo.txt << 'EOF'
help
load_grammar grammar/holyc.grammar
list_rules
show_rule digit
show_rule number
show_grammar
parse_string 123
show_tokens
token_at 0
token_at 1
token_at 2
step
step
step
backtrace
reset
exit
EOF

echo "Running commands automatically..."
echo ""

./holyc_debug < /tmp/simple_demo.txt

echo ""
echo "=== Demo Complete ==="
echo ""
echo "To run interactively: ./holyc_debug"
