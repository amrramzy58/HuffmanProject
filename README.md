# HuffmanProject
look omar, after reviewing the roadmap with Claude, these are the files we will need :

## Roadmap

# Phase 1: Building functions (files)

| # | File           | Function                              | What it does                                       | Responsible |
|---|----------------|---------------------------------------|----------------------------------------------------|-------------|
| 1 | HuffmanNode.h  | `HuffmanNode()` + `HuffmanNode(s, f)` | Create an internal node or a leaf                  | Amr         |
| 2 | SortedList     | `insertSorted(node)`                  | Insert a node keeping the list sorted by frequency | Amr         |
| 3 | SortedList     | `removeFirst()`                       | Remove and return the smallest node                | Amr         |
| 4 | SortedList     | `isEmpty()` / `size()`                | Check or count the nodes                           | Amr         |
| 5 | SortedList     | destructor                            | Free all nodes (no memory leak)                    | Amr         |
| 6 | CodeTable      | `set(byte, code)` / `get(byte)`       | Store and fetch the code of a byte                 | Amr         |
| 7 | FrequencyTable | `count(byte)`                         | Add 1 to the counter of this byte                  | Amr         |
| 8 | FrequencyTable | `print()`                             | Show the frequency table                           | Amr         |

# Phase 2: Tree and codes

| #  | File        | Function                 | What it does                                        | Responsible |
|----|-------------|--------------------------|-----------------------------------------------------|-------------|
| 9  | HuffmanTree | `buildFromFrequencies()` | merge the two smallest nodes until one root remains | Amr         |
| 10 | HuffmanTree | `generateCodes()`        | recursion: left = 0, right = 1                      | Amr         |
| 11 | HuffmanTree | `buildFromCodes()`       | Rebuild the tree from saved codes (for decoding)    | Amr         |

# Phase 3: Bits and files

| #  | File       | Function                              | What it does                                   | Responsible |
|----|------------|---------------------------------------|------------------------------------------------|-------------|
| 12 | ByteBuffer | `add(byte)` + grow                    | Growable array that doubles when full          | Amr         |
| 13 | BitIO      | `BitWriter::writeBit()` / `flush()`   | Pack bits into bytes, pad the last byte with 0 | Omar        |
| 14 | BitIO      | `BitReader::readBit()` / `bitsLeft()` | Read bits one by one                           | Omar        |
| 15 | FileUtils  | `readFile()` / `writeFile()`          | Read and write a whole binary file             | Omar        |
| 16 | CodeFile   | `writeCodeFile()` / `readCodeFile()`  | Save and load the .cod text file               | Omar        |

# Phase 4: Putting it together

| #  | File       | Function           | What it does                                        | Responsible |
|----|------------|--------------------|-----------------------------------------------------|-------------|
| 17 | Compressor | `encodeRound()`    | One compression pass: count, tree, codes, bits      | Omar        |
| 18 | Compressor | `decodeRound()`    | One decompression pass: rebuild tree, read bits     | Omar        |
| 19 | Compressor | `compressFile()`   | Run the rounds, keep a round only if it saves space | Omar        |
| 20 | Compressor | `decompressFile()` | Restore the original file from .com + .cod          | Omar        |
| 21 | Compressor | `showTable()`      | Print the codes of a compressed file                | Omar        |
| 22 | main.cpp   | `main()`           | Command line options or the 1 to 4 menu             | Omar        |

# Phase 5: File picker (last step)

| #  | File       | Function                       | What it does                                                          | Responsible |
|----|------------|--------------------------------|-----------------------------------------------------------------------|-------------|
| 23 | FilePicker | `pickFile()`                   | Open the Windows "Open file" window and return the chosen path        | Amr         |
| 24 | main.cpp   | `menu()` update                | After choosing 1, 2 or 3, ask: 1. pick it in a window, 2. type a path | Amr         |
| 25 | Build      | add `FilePicker.cpp`           | Add it to the compile command (the dialog library links by itself)    | Amr         |
