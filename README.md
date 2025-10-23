# 🎮 Mini-Terraria 2D (BlockQuest)

> **Proiect P2 - Facultate An 2**  
# 🎮 Blocken

![C++](https://img.shields.io/badge/C++-17-blue) ![SFML](https://img.shields.io/badge/SFML-3.0-green) ![Platform](https://img.shields.io/badge/Platform-macOS-lightgrey)

> Un joc 2D sandbox-adventure realizat în C++ cu SFML

## � Quick Start

```bash
# 1. Instalează SFML
brew install sfml

# 2. Build & Run
make
make run
```

## 📖 Documentație Completă

**👉 Citește [GUIDE.md](GUIDE.md) pentru documentația completă!**

GUIDE.md conține tot ce ai nevoie:
- ✅ Setup și instalare detaliată
- ✅ Arhitectură și design OOP
- ✅ Detalii tehnice (fizică, coliziuni, save/load)
- ✅ Gameplay și features
- ✅ Plan de dezvoltare (TODO)
- ✅ Ghid pentru demonstrația la facultate

## 🎮 Controale Rapide

| Tastă | Acțiune |
|-------|---------|
| **A / D** | Mișcare |
| **Spațiu** | Săritură |
| **Click stânga** | Distruge bloc |
| **Click dreapta** | Plasează bloc |
| **1-5** | Selectează slot inventar |
| **ESC** | Exit |

## � Structură

```
Blocken/
├── src/           # Implementation (.cpp)
├── include/       # Headers (.h)
├── assets/        # Texturi, sunete, fonturi
├── worlds/        # Save files
├── GUIDE.md       # 📖 Documentație completă
└── Makefile       # Build system
```

## ✨ Features

✅ Player cu fizică realistă  
✅ World cu tile-map distrugibil  
✅ Sistem de inventar (10 slots)  
✅ Coliziuni AABB  
✅ Camera smooth following  
✅ Save/Load world (binary format)  
✅ UI (health, inventar, debug)  
✅ Mining & placing cu reach distance  

## 🎓 Pentru Facultate

Proiectul demonstrează:
- **OOP solid** (8 clase, design patterns)
- **Fișiere** (save/load binary)
- **Structuri de date** (2D grid, inventar)
- **Grafică 2D** (SFML)
- **Fizică** (gravitație, coliziuni)

## 🎮 Demo Visual

Ce vei vedea când rulezi:
- 🌍 Teren generat procedural (dealuri)
- 🏃 Player albastru care se mișcă fluid
- 💚 Health bar și inventar în colț
- � Poți să spargi și să construiești blocuri

---

**📄 Licență:** Educational purposes only  
**🔗 [Documentație Completă →](GUIDE.md)**
