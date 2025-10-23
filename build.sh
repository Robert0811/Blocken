#!/bin/bash

# 🎮 Mini-Terraria 2D - Quick Build Script
# Acest script verifică prerequisites și compilează proiectul

echo "🎮 Mini-Terraria 2D - Build Script"
echo "=================================="
echo ""

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check C++ compiler
echo "🔍 Checking C++ compiler..."
if command -v g++ &> /dev/null; then
    echo -e "${GREEN}✓${NC} g++ found: $(g++ --version | head -n 1)"
elif command -v clang++ &> /dev/null; then
    echo -e "${GREEN}✓${NC} clang++ found: $(clang++ --version | head -n 1)"
else
    echo -e "${RED}✗${NC} No C++ compiler found!"
    exit 1
fi

# Check SFML
echo ""
echo "🔍 Checking SFML..."
if brew list sfml &> /dev/null; then
    echo -e "${GREEN}✓${NC} SFML installed: $(brew list --versions sfml)"
else
    echo -e "${YELLOW}⚠${NC} SFML not found. Installing..."
    brew install sfml
fi

# Create build directories
echo ""
echo "📁 Creating build directories..."
mkdir -p build bin
echo -e "${GREEN}✓${NC} Directories created"

# Clean previous build
echo ""
echo "🧹 Cleaning previous build..."
make clean > /dev/null 2>&1
echo -e "${GREEN}✓${NC} Clean complete"

# Build project
echo ""
echo "🔨 Building project..."
if make; then
    echo ""
    echo -e "${GREEN}✓✓✓ Build successful! ✓✓✓${NC}"
    echo ""
    echo "🎮 Run the game with:"
    echo "   ./bin/blocken"
    echo ""
    echo "Or use:"
    echo "   make run"
    echo ""
else
    echo ""
    echo -e "${RED}✗✗✗ Build failed! ✗✗✗${NC}"
    echo ""
    echo "Check errors above and fix them."
    exit 1
fi
