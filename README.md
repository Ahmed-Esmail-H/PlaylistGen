# PlaylistGen
Ahmed Esmail | Allen Lin | Cade Challenger

Enter songs you like and get a playlist of new songs that sound similar, ranked with a max-heap and with merge sort.


## Requirements
You only need these three things. raylib and raygui are downloaded automatically during the build.
* Git
* CMake 3.16+
* A C++17 compiler
	- Windows: Visual Studio 2022 or newer (with "Desktop development with C++")
	- macOS: `xcode-select --install` and `brew install cmake`


## Clone and build
```
git clone https://github.com/Ahmed-Esmail-H/PlaylistGen.git
cd PlaylistGen
cmake -B build
cmake --build build
```

The first build takes a minute or two because it downloads and compiles raylib.

## Run
* Windows (Visual Studio), from Git Bash: `./build/Debug/PlaylistGen.exe`
* Windows (Visual Studio), from Command Prompt: `build\Debug\PlaylistGen.exe`
* macOS: `./build/PlaylistGen`

### Or run from Visual Studio
1. **File → Open → Folder** and select the `PlaylistGen` folder.
2. Wait for `CMake generation finished.` in the Output panel.
3. Choose **PlaylistGen.exe** from the **Select Startup Item** dropdown and press **F5**.


## Data
`data/dataset.csv` is [the Spotify Tracks Dataset](https://www.kaggle.com/datasets/maharshipandya/-spotify-tracks-dataset) from Kaggle.