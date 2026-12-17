# Audio Player

A dual-version Quran audio player project, organized into two independent implementations.

## Project versions

| Version | Technologies | Description |
|---|---|---|
| [01 - C++ Version](01-Cpp-Version/) | C++, OOP, Doubly Linked Lists, Windows MCI | Console-based playlist manager and audio playback |
| [02 - HTML Version](02-HTML-Version/) | HTML, CSS, JavaScript | Browser-based Arabic Quran audio player |

## Important notes

- The C++ implementation uses the Windows Multimedia API (MCI) and is intended for Windows.
- The browser version does not include Quran audio files. Select local audio files from your device using the file picker.
- Audio files are intentionally excluded from this repository. Only upload audio that you have permission to distribute.
- The two implementations are independent; their source code and setup instructions are kept separate.

## Repository structure

```text
Audio-Player/
├── 01-Cpp-Version/
│   ├── src/
│   │   └── main.cpp
│   └── README.md
├── 02-HTML-Version/
│   ├── index.html
│   └── README.md
├── README.md
└── .gitignore
```


# - C++ Version

A Windows console-based audio playlist manager implemented in C++.

## Features

- Manage multiple playlists.
- Add and remove songs.
- Display playlists and their songs.
- Search for a song by title.
- Play, pause, resume, stop, and navigate between songs.
- Doubly linked-list structures for playlists and songs.
- Windows MCI integration for audio playback.

## Technologies

- C++
- Object-Oriented Programming (OOP)
- Doubly Linked Lists
- Windows Multimedia API (MCI)

## Requirements

- Windows 10/11
- A C++ compiler such as MinGW-w64 or Microsoft Visual C++
- Windows Multimedia library (`winmm.lib`)

## Build

### MinGW-w64

Run from this directory:

```bash
g++ src/main.cpp -o AudioPlayer.exe -lwinmm
```

Then run:

```bash
AudioPlayer.exe
```

### Visual Studio Developer Command Prompt

```bat
cl /EHsc src\main.cpp winmm.lib
```

## Audio files

When adding a song, enter the full path to an audio file on your own computer, for example:

```text
C:\Users\YourName\Music\sample.mp3
```

Do not use paths copied from another computer. Audio files are not included in this repository.

## Platform limitation

This version depends on Windows-specific headers and the Windows MCI API. It is not cross-platform.

## Notes

This repository contains a clean, standalone implementation based on the project functionality described by its author. Playback behavior should be verified on a Windows machine with the required audio files.


# - HTML Version

A browser-based Arabic Quran audio player with a responsive interface.

## Features

- Arabic right-to-left interface.
- Separate reciter playlists.
- Select a surah from the playlist.
- Load audio files locally using the browser file picker.
- Play, pause, stop, and navigate between tracks.
- Responsive layout for desktop and mobile.

## Technologies

- HTML5
- CSS3
- JavaScript
- HTML5 Audio API

## Run

1. Open `index.html` in a modern browser.
2. Choose a surah from a reciter's playlist.
3. Click **Choose audio file** and select the matching audio file from your device.
4. Use the playback controls.

## Audio files and privacy

Audio files are not included in this repository. The browser reads the selected file locally through the file picker; the project does not upload it to a server. Select files you have permission to use.

## Compatibility

Use a recent version of Chrome, Edge, Firefox, or Safari.

## Author

Mohamed Alwerdany
