- 🎵 MP3 Tag Reader (C)

This project implements an MP3 Tag Reader in C to read and display metadata information stored in MP3 audio files such as title, artist, album, genre, and year.

- 📌 Description

The MP3 Tag Reader project is a C-based application used to read and display metadata information stored in MP3 audio files. It extracts ID3 tags such as song title, artist name, album name, genre, and year from an MP3 file and displays them to the user. This project helps in understanding file handling, string manipulation, structures, and binary file operations in C programming.

- ⭐ Features

- 🎶 Read MP3 metadata tags
- 🧑 Display artist name
- 💿 Display album name
- 📅 Display year of release
- 🏷️ Read genre and comments
- ⚡ Fast and efficient processing
- 📁 Uses binary file handling in C

- 🛠️ Technologies Used

- Programming Language: C
- Concepts Used:
- File Handling
- Binary File Operations
- Structures
- Pointers
- String Manipulation
- Command Line Arguments

- 📂 Project Structure


- MP3-Tag-Reader
- │
- ├── main.c          -> Main program execution
- ├── edit.c          -> Edit tag functionalities
- ├── edit.h          -> Header file for edit functions
- ├── header.h        -> Common declarations and macros
- ├── helper.c        -> Helper functions
- ├── helper.h        -> Helper function declarations
- ├── view.c          -> Display MP3 tag information
- ├── Mp3             -> Executable file
- ├── sample.mp3      -> Sample MP3 file for testing
- └── Makefile        -> Build automation file


- ⚙️ How It Works

- User provides the MP3 file name through command line arguments.
- The program opens the MP3 file in binary mode.
- ID3 tags are identified and extracted from the file.
- Each metadata field such as title, artist, album, and year is processed.
- Extracted information is displayed to the user in readable format.