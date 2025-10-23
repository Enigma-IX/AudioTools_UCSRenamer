# Architecture

An example of how to architect applications in C++.

## Build

Generate project files/build using CMake. I like to make a directory called `build` at the root and then run
```
cmake ..
```
from that directory. This will generate relevant project files which you can then use to build and run.

## Notes
OpenGL and GLFW is simply used as an example, substitute what you like.

# TODO :

---

## ⚙️ Structure générale de l’application

### 1. **Asset Browser / File Input Panel**

* Sélection de fichiers, dossier ou drag & drop
* Option “Include subfolders”
* Filtrage par extension (.wav, .aiff, etc.)
* Compteur d’assets trouvés

💡 *Option utile* : un indicateur si certains fichiers sont déjà nommés en UCS (→ skip ou update possible)

---

### 2. **Preview / Mapping Panel**

Affiche sous forme de table :

| ✅ | Old Filename | Suggested UCS Name | Category | Subcategory | Match % | Metadata preview |
| - | ------------ | ------------------ | -------- | ----------- | ------- | ---------------- |

* Bouton “Edit name manually” sur chaque ligne
* Possibilité de filtrer ou trier par catégorie ou match score
* Surlignage des collisions (doublons de nom)

💡 *Option utile* : vue en “diff” visuelle entre ancien et nouveau nom

---

### 3. **UCS Database Panel + Quick UCS Search Panel**

* Sélection du fichier `.db` (ou `.csv`, `.json` selon format)
* Bouton pour **recharger la DB**
* Champ de recherche manuelle dans la DB (ex : “search whoosh”)
* Indicateur du nombre de catégories / sous-catégories
* Option pour mapper une DB custom (par ex. interne à un studio)

💡 *Option bonus* : affichage d’un résumé (version, source, date de la DB)

---

### 4. **Metadata Panel (audio preview + info)**

Quand on clique un fichier :

* Lecture audio rapide (waveform simple)
* Affichage metadata : Sample rate, Bit depth, Channels, Duration
* Tags ou “category hints” extraits des metadata (BWF Description, etc.)

💡 *Utile* pour aider à choisir la bonne catégorie UCS manuellement si le matching auto échoue.

---

### 5. **Rename Settings / Rules Panel**

Définit **comment** le renommage est généré :

* Format du nom (e.g. `Category_SubCategory_Descriptor_Var#_Designer.wav`)
* Gestion des espaces, underscores, capitalisation
* Stratégie de résolution des doublons (“_01”, “_a”, etc.)
* Option de **simulation (dry run)**
* Checkbox : “Write UCS metadata in BWF Description field”

💡 *Très utile* : bouton **“Test rename”** sur un échantillon

---

### 6. **Output / Logging Panel**

* Affiche la progression du renommage
* Logs (warnings, erreurs, fichiers ignorés)
* Résumé : combien renommés / ignorés / erreurs
* Bouton **“Export log”** (.txt ou .csv)

💡 *Option utile* : possibilité d’annuler le dernier batch (“Undo last rename”)

---

### 7. **Batch Processing Panel (optionnel mais pro)**

Si tu veux pousser plus loin :

* Queue de tâches (plusieurs dossiers, plusieurs DBs)
* Paramètres par batch
* Export/import de preset de configuration

---

### 8. **Preferences / Settings Panel**

* Choix du thème (clair/sombre)
* Dossier par défaut
* Raccourcis clavier
* Mode “Studio” (verrouille certains réglages sensibles)
* Langue (EN/FR)

---

### 9. **Help / UCS Reference Panel**

* Mini référence UCS intégrée (table de catégories)
* Lien vers la spec officielle UCS
* Aide contextuelle (“?” sur chaque champ)

---

## 🧠 Workflow résumé

1. **Choix du dossier / fichiers audio**
2. **Chargement de la base UCS**
3. **Analyse + matching automatique**
4. **Ajustements manuels (preview panel)**
5. **Simulation (dry run)**
6. **Rename + log + possibilité d’annuler**

---

Souhaites-tu que je te fasse une **maquette visuelle (wireframe)** de l’interface avec tous ces panels, pour t’aider à planifier l’UI (type desktop app / Electron / Qt / web app)?
Ce serait utile pour clarifier le layout (gauche = browser, centre = table, droite = details).
