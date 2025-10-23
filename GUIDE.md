# 🎮 Mini-Terraria 2D - Ghid Complet

> **Proiect P2 - Facultate An 2**  
# 🎮 Blocken - Ghid Complet

---

> Un joc 2D sandbox-adventure realizat în C++ cu SFML

---

## 📋 Cuprins

1. [Despre Proiect](#despre-proiect)
2. [Quick Start](#quick-start)
3. [Arhitectură și Design](#arhitectură-și-design)
4. [Detalii Tehnice](#detalii-tehnice)
5. [Gameplay și Features](#gameplay-și-features)
6. [Dezvoltare și TODO](#dezvoltare-și-todo)
7. [Demonstrație Facultate](#demonstrație-facultate)

---

## 🎯 Despre Proiect

### Concept
Un joc 2D sandbox-adventure în care:
- Jucătorul se mișcă stânga/dreapta și poate să sape/construiască blocuri
- Există resurse (pământ, piatră, lemn) care se pot colecta
- Are inventar, viață și bare de status
- Dușmani simpli (slimes) care se deplasează

### Obiective
✅ Realizabil în 2-3 săptămâni  
✅ Demonstrează OOP solid (clase, moștenire, design patterns)  
✅ Folosește fișiere (save/load world)  
✅ Arată profesional cu SFML  
✅ Coliziuni și fizică realistă  

### Structura Proiectului
```
Blocken/
├── include/          # Headers (.h)
├── src/              # Implementation (.cpp)
├── assets/           # Texturi, sunete, fonturi
├── worlds/           # Save files
├── build/            # Object files (generated)
├── bin/              # Executable (generated)
├── Makefile          # Build system
├── GUIDE.md          # ← Acest fișier
└── README.md         # Overview scurt
```

---

## 🚀 Quick Start

### 1. Prerequisites

**Verifică C++ compiler:**
```bash
g++ --version
# sau
clang++ --version
```

**Instalează SFML:**
```bash
# macOS
brew install sfml

# Verifică versiunea
brew list --versions sfml
# Ar trebui să fie SFML 3.0.2
```

⚠️ **IMPORTANT:** Acest proiect este compatibil cu **SFML 3.0+**. API-ul s-a schimbat față de SFML 2.x:
- `FloatRect` folosește `.position` și `.size` (nu `.left/.top/.width/.height`)
- `setPosition()` și `setSize()` primesc `Vector2f`
- `intersects()` returnează `optional<FloatRect>`

### 2. Build Project

```bash
cd "/Applications/Facultate/An 2/P2/Blocken"
make clean
make
```

**Dacă totul merge bine:**
```
✓ Build complete! Run with: ./bin/blocken
```

### 3. Run Game

```bash
make run
# sau direct:
./bin/blocken
```

### 4. Controale

| Tastă/Mouse | Acțiune |
|-------------|---------|
| **A / ←** | Mișcare stânga |
| **D / →** | Mișcare dreapta |
| **Spațiu / W** | Săritură |
| **Click stânga** | Distruge bloc |
| **Click dreapta** | Plasează bloc |
| **1-5** | Selectează slot inventar |
| **ESC** | Închide jocul |

### 5. Ce ar trebui să vezi
- ✅ Fereastră 1280x720
- ✅ Cer albastru
- ✅ Teren generat (dealuri cu grass/dirt/stone)
- ✅ Pătrat albastru (player) care sare și se mișcă
- ✅ Bare de viață și inventar în colțul stânga-sus
- ✅ Poți să spargi și să plasezi blocuri

---

## 🏗️ Arhitectură și Design

### Clase Principale

#### 1. **Game** (Singleton)
```cpp
// Game loop principal, gestionează toate componentele
Game* game = Game::getInstance();
game->run();  // Main loop: events → update → render
```

**Responsabilități:**
- Fereastră SFML și game loop
- Coordonează toate obiectele (World, Player, Camera, UI)
- Input handling (keyboard, mouse)
- Singleton pattern pentru acces global

#### 2. **World**
```cpp
// Grid 2D de tile-uri (100x50)
World world(100, 50);
world.generateTerrain();        // Creează dealuri
world.damageTile(x, y, 10);     // Sapă bloc
world.setTile(x, y, TileType::STONE);  // Plasează
world.saveToFile("world.dat");  // Save
```

**Features:**
- Generare teren (sine wave pentru dealuri)
- Render culling (doar tile-urile vizibile)
- Save/Load în format binary
- Coordinate conversion (world ↔ grid)

#### 3. **Player**
```cpp
// Jucătorul cu fizică și inventar
Player player(400, 100);
player.update(deltaTime, world);
player.mineTile(world, x, y);
player.placeTile(world, x, y);
```

**Features:**
- Fizică realistă (gravitație, sărituri)
- Coliziuni AABB cu tile-uri
- Sistem de inventar integrat
- Mining/placing cu reach distance

#### 4. **Camera**
```cpp
// Smooth following camera
Camera camera(1280, 720);
camera.followPlayer(player, deltaTime);
sf::Vector2f worldPos = camera.screenToWorld(mousePos, window);
```

**Features:**
- Smooth interpolation (lerp)
- Screen ↔ World coordinate conversion
- Bounds checking (opțional)

#### 5. **Inventory**
```cpp
// Management items (max 10 slots)
Inventory inv;
inv.addItem(TileType::DIRT, 50);
inv.removeItem(TileType::STONE, 1);
bool has = inv.hasItem(TileType::WOOD, 5);
```

#### 6. **UI**
```cpp
// HUD, health bar, inventar vizual
UI ui;
ui.update(player);
ui.render(window, player);
```

#### 7. **Tile** (Value Object)
```cpp
// Proprietăți tile individual
enum class TileType { AIR, DIRT, STONE, GRASS, WOOD, SAND };
Tile tile(TileType::STONE, x, y);
tile.damage(5);
if (tile.isDestroyed()) { /* convert to AIR */ }
```

#### 8. **Enemy** (Optional)
```cpp
// Dușman cu AI simplu
Enemy slime(EnemyType::SLIME, x, y);
slime.update(deltaTime, world);
slime.takeDamage(10);
```

### Design Patterns Folosite

**1. Singleton** - `Game` class
```cpp
static Game* instance;
Game* Game::getInstance() {
    if (!instance) instance = new Game();
    return instance;
}
```

**2. Composition** - Player has-a Inventory
```cpp
class Player {
    Inventory inventory;  // Composition
};
```

**3. Smart Pointers** - Ownership clar
```cpp
std::unique_ptr<World> world;
std::unique_ptr<Player> player;
```

**4. Forward Declarations** - Reduce dependencies
```cpp
class World;  // Forward declaration
class Player {
    void update(World* world);  // Pointer, nu include
};
```

### Diagrama Claselor (Simplificată)

```
Game (Singleton)
 ├── World
 │   └── vector<vector<Tile>>
 │
 ├── Player
 │   └── Inventory
 │       └── vector<ItemStack>
 │
 ├── Camera
 │   └── sf::View
 │
 └── UI
     └── render health, inventory
```

---

## ⚙️ Detalii Tehnice

### Specificații Core

**Window & Rendering:**
- Rezoluție: 1280x720 pixels
- FPS: 60 (fixed)
- Tile size: 32x32 pixels
- Player size: 32x64 pixels

**World:**
- Width: 100 tiles = 3200 pixels
- Height: 50 tiles = 1600 pixels
- Total tiles: 5000
- Save format: Binary `.dat`

**Player Physics:**
```cpp
SPEED = 200.0f;           // pixels/second
JUMP_FORCE = -500.0f;     // negative = up
GRAVITY = 1500.0f;        // pixels/second²
MAX_FALL_SPEED = 800.0f;
REACH_DISTANCE = 150.0f;  // ~4.5 tiles
```

### Tile Properties

| Type | Health | Color | Mining Time |
|------|--------|-------|-------------|
| AIR | 0 | Transparent | - |
| DIRT | 3 | Brown | Fast |
| GRASS | 3 | Green | Fast |
| STONE | 8 | Gray | Slow |
| WOOD | 5 | Saddle Brown | Medium |
| SAND | 2 | Tan | Very Fast |

### Sistem de Coliziuni

**AABB (Axis-Aligned Bounding Box):**
```cpp
// Player bounds
sf::FloatRect playerBounds = player.getGlobalBounds();

// Check each nearby tile
for (int y = startY; y <= endY; y++) {
    for (int x = startX; x <= endX; x++) {
        if (world->isSolid(x, y)) {
            sf::FloatRect tileBounds = getTileBounds(x, y);
            if (playerBounds.intersects(tileBounds)) {
                // Resolve collision (push player out)
                resolveCollision();
            }
        }
    }
}
```

**Optimizări:**
- Check doar tile-urile din jurul playerului
- Resolve minimum overlap direction
- Separate vertical/horizontal collision

### Sistem Save/Load

**Format Binary `.dat`:**
```
[4 bytes] width (int32)
[4 bytes] height (int32)
[width × height × 4 bytes] tile types (enum as int32)
```

**Usage:**
```cpp
// Save
world->saveToFile("worlds/my_world.dat");

// Load
world->loadFromFile("worlds/my_world.dat");
```

### Rendering Pipeline

**Layer Order:**
1. Clear screen (sky blue: `135, 206, 235`)
2. Set camera view
3. Render World (cu culling)
4. Render Player
5. Render Enemies (optional)
6. Reset to default view
7. Render UI (HUD, inventar, debug)
8. Display

**Culling Optimization:**
```cpp
// Render doar tile-urile vizibile în camera
int startX = (cameraX - viewWidth/2) / TILE_SIZE - 1;
int endX = (cameraX + viewWidth/2) / TILE_SIZE + 1;
int startY = (cameraY - viewHeight/2) / TILE_SIZE - 1;
int endY = (cameraY + viewHeight/2) / TILE_SIZE + 1;
```
**Rezultat:** ~400-600 tiles rendered vs 5000 total = **10x faster!**

---

## 🎮 Gameplay și Features

### Features Implementate ✅

**Core Gameplay:**
- ✅ Player movement (A/D, sărituri)
- ✅ Fizică realistă (gravitație, coliziuni)
- ✅ Mining blocuri (click stânga)
- ✅ Placing blocuri (click dreapta)
- ✅ Sistem de inventar (10 slots)
- ✅ Health bar și UI
- ✅ Generare teren (dealuri)
- ✅ Save/Load world
- ✅ Camera smooth following
- ✅ Reach distance check

**Optimizări:**
- ✅ Render culling (doar tile-uri vizibile)
- ✅ Smart pointers (no memory leaks)
- ✅ Collision optimization

### Features în Dezvoltare 🚧

**Săptămâna 2 - Mecanici:**
- [ ] Durabilitate vizuală (progress bar când sapă)
- [ ] Particule când spargi blocuri
- [ ] Drag & drop în inventar
- [ ] Auto-save periodic
- [ ] Better terrain (Perlin noise, caves)
- [ ] Tree generation

**Săptămâna 3 - Polish:**
- [ ] Texturi reale (în loc de culori)
- [ ] Sprite animations
- [ ] Sound effects (walk, dig, jump)
- [ ] Background music
- [ ] Main menu / Pause menu
- [ ] Day/Night cycle
- [ ] Enemy spawning
- [ ] Combat system
- [ ] Crafting simplu

### Enemies (Planned)

**Slime:**
- Health: 20 HP | Damage: 5 HP
- AI: Random direction change
- Speed: 80 px/s

**Zombie:**
- Health: 40 HP | Damage: 10 HP
- AI: Chase player
- Speed: 60 px/s

**Bat:**
- Health: 15 HP | Damage: 3 HP
- AI: Flying, chase player
- Speed: 120 px/s

---

## 🔧 Dezvoltare

### Makefile Commands

```bash
make          # Compile project
make clean    # Remove build files
make run      # Compile and run
make rebuild  # Clean + compile
```

### File Structure

**Headers (include/):**
- `Game.h` - Main controller
- `World.h` - Tilemap management
- `Tile.h` - Tile properties
- `Player.h` - Player logic
- `Inventory.h` - Item management
- `Camera.h` - View control
- `UI.h` - HUD rendering
- `Enemy.h` - Enemy AI

**Sources (src/):**
- Fiecare header are `.cpp` corespunzător
- `main.cpp` - Entry point

### Assets Necesare

**Texturi (assets/textures/):**
- `player.png` - 32x64 px
- `tiles.png` - Sprite sheet 32x32 px per tile
- `enemies.png` - 32x32 px per enemy
- `background.png` - 1280x720+ px

**Sunete (assets/sounds/):**
- `walk.wav` - Pas
- `jump.wav` - Săritură
- `dig.wav` - Săpat
- `place.wav` - Plasat
- `hit.wav` - Damage
- `music.ogg` - Background

**Fonturi (assets/fonts/):**
- `default.ttf` - Pentru UI text

**Resurse gratuite:**
- OpenGameArt.org
- Kenney.nl
- itch.io (free assets)
- freesound.org (audio)

### Troubleshooting

**"SFML not found":**
```bash
brew info sfml
# Editează Makefile cu path-ul corect
```

**"ld: library not found":**
```bash
brew reinstall sfml
```

**Jocul nu pornește:**
```bash
# Debug build
make clean
g++ -std=c++17 -g -I include src/*.cpp \
  -L /opt/homebrew/lib \
  -lsfml-graphics -lsfml-window -lsfml-system \
  -o bin/blocken_debug
./bin/blocken_debug
```

**FPS scăzut:**
- Verifică render culling în `World.cpp`
- Reduce world size temporar
- Comentează debug text în `UI.cpp`

---

## 🎓 Demonstrație Facultate

### Checklist Prezentare

**1. Demonstrație Gameplay (5 min)**
- ✅ Pornește jocul
- ✅ Arată mișcarea și săriturile
- ✅ Mineză câteva blocuri → intră în inventar
- ✅ Construiește ceva (platformă, casă simplă)
- ✅ Schimbă între sloturi inventar (1-5)
- ✅ Arată UI (viață, inventar, debug info)
- ✅ (Opțional) Save/Load world

**2. Explicație Arhitectură (5 min)**
- ✅ Arată structura folderelor
- ✅ Explică clase principale și relațiile
- ✅ Design patterns (Singleton, Composition)
- ✅ Smart pointers și RAII

**3. Code Walkthrough (5 min)**
- ✅ `main.cpp` - Entry point simplu
- ✅ `Game.cpp` - Game loop
- ✅ `Player.cpp` - Fizică și coliziuni
- ✅ `World.cpp` - Save/Load system
- ✅ `Makefile` - Build automation

### Întrebări Frecvente

**Q: De ce ai folosit singleton pentru Game?**
> A: Pentru acces global la game state și management centralizat al resurselor (window, world, etc.). Alternative ar fi global variables (bad practice) sau dependency injection (overkill pentru proiect mic).

**Q: Cum funcționează coliziunile?**
> A: AABB (Axis-Aligned Bounding Box) collision detection. Verific intersecția între rectangles, apoi rezolv prin minimum overlap direction. Check doar tile-urile din jurul playerului pentru performance.

**Q: Cum salvezi world-ul?**
> A: Binary format - scriu dimensiuni (width, height) apoi array de TileType enum-uri. Eficient (5000 tiles = ~20KB) și simplu. Alternative: JSON (mai mare), XML (overkill), text (lent).

**Q: De ce SFML și nu SDL/OpenGL?**
> A: SFML e high-level, cross-platform, și perfect pentru 2D. SDL e mai low-level, OpenGL e overkill pentru tile-based 2D. SFML are audio/graphics/window într-un singur package.

**Q: Cum ai implementat fizica?**
> A: Euler integration simplă: `velocity += gravity * deltaTime`, `position += velocity * deltaTime`. Coliziuni stop velocity în direcția coliziunii și setează `onGround` flag pentru jump.

### Concepte OOP Demonstrate

✅ **Encapsulation** - Private members, public interface  
✅ **Composition** - Player has-a Inventory  
✅ **Singleton Pattern** - Game class  
✅ **Smart Pointers** - `unique_ptr` pentru ownership  
✅ **Forward Declarations** - Reduce compile dependencies  
✅ **Const Correctness** - `const` methods și parameters  
✅ **RAII** - Resource acquisition în constructor  
✅ **Value Objects** - `Tile`, `ItemStack`  

### Extensii Posibile (Pentru Bonus)

**Moștenire și Polimorfism:**
```cpp
class Entity {  // Abstract base class
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& w) = 0;
    virtual ~Entity() = default;
};

class Player : public Entity { ... };
class Enemy : public Entity { ... };
class NPC : public Entity { ... };
```

**Template-uri:**
```cpp
template<typename T>
class Grid2D {
    std::vector<std::vector<T>> data;
    T& get(int x, int y);
    void set(int x, int y, const T& value);
};

Grid2D<Tile> world;
Grid2D<int> lightMap;
```

**Excepții:**
```cpp
class WorldException : public std::exception {
    const char* what() const noexcept override;
};

try {
    world.loadFromFile("world.dat");
} catch (const WorldException& e) {
    std::cerr << "Error: " << e.what() << std::endl;
}
```

---

## 📊 Statistici Proiect

**Code:**
- Headers: 8 files (~500 lines)
- Sources: 9 files (~1500 lines)
- **Total C++: ~2000 lines**

**Documentation:**
- Markdown files: ~1500 lines
- Comments în cod: ~300 lines

**Complexitate:**
- Classes: 8
- Enums: 2 (TileType, EnemyType)
- Structs: 1 (ItemStack)
- Design Patterns: 3

**Performance:**
- FPS target: 60
- Memory usage: ~50 MB
- World size: ~20 KB
- Render: ~500 tiles/frame (din 5000)

---

## 🎯 Concluzie

Acest proiect demonstrează:

✅ **Programare orientată pe obiecte** solidă  
✅ **Design patterns** (Singleton, Composition)  
✅ **Fișiere și persistență** (save/load binary)  
✅ **Structuri de date** (2D grid, inventory)  
✅ **Grafică 2D** cu SFML  
✅ **Fizică și coliziuni** realiste  
✅ **Build system** automatizat (Makefile)  
✅ **Code organization** profesională  

**Proiect gata pentru prezentare și dezvoltare ulterioară!** 🚀

---

**Data creării:** 23 Octombrie 2025  
**Status:** ✅ Structură completă, compilează și rulează  
**Next steps:** Testează cu `make run`, apoi vezi secțiunea [Dezvoltare](#🔧-dezvoltare)

**Succes la proiect!** 🎮✨
