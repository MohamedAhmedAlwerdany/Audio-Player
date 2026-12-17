# Audio Player - C++ Version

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
