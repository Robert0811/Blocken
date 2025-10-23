#!/bin/bash
# Fix SFML 3.0 compatibility issues

echo "🔧 Fixing SFML 2.x → 3.0 API changes..."

# Fix Enemy.cpp - Rect API changes
sed -i '' 's/bounds\.left/bounds.position.x/g' src/Enemy.cpp
sed -i '' 's/bounds\.top/bounds.position.y/g' src/Enemy.cpp  
sed -i '' 's/bounds\.width/bounds.size.x/g' src/Enemy.cpp
sed -i '' 's/bounds\.height/bounds.size.y/g' src/Enemy.cpp
sed -i '' 's/tileBounds\.top/tileBounds.position.y/g' src/Enemy.cpp
sed -i '' 's/tileBounds\.left/tileBounds.position.x/g' src/Enemy.cpp

# Fix Player.cpp - same issues
sed -i '' 's/bounds\.left/bounds.position.x/g' src/Player.cpp
sed -i '' 's/bounds\.top/bounds.position.y/g' src/Player.cpp
sed -i '' 's/bounds\.width/bounds.size.x/g' src/Player.cpp
sed -i '' 's/bounds\.height/bounds.size.y/g' src/Player.cpp
sed -i '' 's/tileBounds\.top/tileBounds.position.y/g' src/Player.cpp
sed -i '' 's/tileBounds\.left/tileBounds.position.x/g' src/Player.cpp

echo "✅ Fixed Rect API (left/top/width/height → position/size)"
echo "⚠️  Manual fixes needed:"
echo "   - FloatRect constructors (4 args → 2 Vector2f)"
echo "   - setPosition() calls"
echo "   - intersects() method"
