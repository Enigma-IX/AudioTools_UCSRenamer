# UCS Renamer

UCS Renamer is an audio tool for quickly and accurately renaming audio files according to the UCS naming convention ([Universal Category System](https://universalcategorysystem.com)).
This project is open-source and could be extensible to any type of database-based renaming like UCS.

## Build

Generate project files/build using CMake. 

*I like to make a directory called `build` at the root and then run*
```
cmake ..
```
*from that directory. This will generate relevant project files which you can then use to build and run.*

## Dependencies
- OpenGL
- Glad
- GLM 
- GLFW 3 *([my own fork](https://github.com/Enigma-IX/imgui))*
- Dear ImGUI - docking *([my own fork](https://github.com/Enigma-IX/glf))*

# Features :

---

## ⚙️ Panels

### 1. **Asset Browser Panel**

* File selection
* Filtering by extension (.wav, .aiff, etc.) - **TO DO**

---

### 2. **Preview / Mapping Panel**

Displayed an table:

| ✅ | Old Filename | Suggested UCS Name | Category | Subcategory | Match % | Metadata preview |
| - | ------------ | ------------------ | -------- | ----------- | ------- | ---------------- |

* Highlighting duplicate names - **TO DO**

---

### 3. **UCS Database Panel + Quick UCS Search Panel** - **TO DO**

* Database selector `.db` (or `.csv`, `.json`) - **TO DO**
* Manual category search in DB - **TO DO**

---

### 4. **Metadata Panel** - **TO DO**

* Metadata preview : Sample rate, Bit depth, Channels, Duration etc - **TO DO**

---

### 5. **Rename Settings / Rules Panel** - **TO DO**

Add optional renaming feature :

* Regex support - **TO DO**
* Suffix/Prefix - **TO DO**
* Numbering - **TO DO**
* auto avoid duplicated names (“_01”, “_a”, etc.) - **TO DO**
* Checkbox : “Write UCS metadata in BWF Description field” - **TO DO**

---

### 6. **Output / Logging Panel** - **TO DO**

* Display renaming logs - **TO DO**
* Button **“Export log”** (.txt ou .csv) - **TO DO**

---

### 7. **Settings Panel** - **TO DO**

* Saving rename presets - **TO DO**
* Layout profiles - **TO DO**
* Customise theme - **TO DO**
* Shortcuts - **TO DO**
* Languages - **TO DO**

---

Souhaites-tu que je te fasse une **maquette visuelle (wireframe)** de l’interface avec tous ces panels, pour t’aider à planifier l’UI (type desktop app / Electron / Qt / web app)?
Ce serait utile pour clarifier le layout (gauche = browser, centre = table, droite = details).
