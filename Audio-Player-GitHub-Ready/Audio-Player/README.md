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

## Author

Mohamed Alwerdany
