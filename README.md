# MP3
A menu-driven MP3 Tag Reader and Editor developed using C programming. It supports viewing and editing ID3 metadata tags, including song title, artist, album, year, genre, and comments. Implemented using file handling, structures, pointers, and bitwise operations.


## Features

- View MP3 file metadata using `-v`.
- Edit song title using `-t`.
- Edit artist name using `-a`.
- Edit album name using `-A`.
- Edit year using `-y`.
- Edit genre using `-m`.
- Edit comment using `-c`.
- Display usage instructions using `--help`.

## Sample Execution

**View MP3 tags**
```bash
./a.out -v sample.mp3
```

**Edit song title**
```bash
./a.out -e -t sunny sample.mp3
```

**Output**
```text
MP3 TAG UPDATED SUCCESSFULLY!
```

**Verify updated tag**
```bash
./a.out -v sample.mp3
```

The updated title is displayed successfully.

## Technologies Used
- C Programming
- File Handling
- Structures
- Pointers
- Bitwise Operations
- ID3 Tag Handling
