# HuffmanProject
look omar, after reviewing the roadmap with Claude, these are the files we will need :

## Roadmap

# Phase 1: Building functions (files)

| # | File           | Function                              | What it does                                       |
|---|----------------|---------------------------------------|----------------------------------------------------|
| 1 | HuffmanNode.h  | `HuffmanNode()` + `HuffmanNode(s, f)` | Create an internal node or a leaf                  |
| 2 | SortedList     | `insertSorted(node)`                  | Insert a node keeping the list sorted by frequency |
| 3 | SortedList     | `removeFirst()`                       | Remove and return the smallest node                |
| 4 | SortedList     | `isEmpty()` / `size()`                | Check or count the nodes                           |
| 5 | SortedList     | destructor                            | Free all nodes (no memory leak)                    |
| 6 | FrequencyTable | `count(byte)`                         | Add 1 to the counter of this byte                  |
| 7 | FrequencyTable | `print()`                             | Show the frequency table                           |

# Phase 2: Tree and codes

| #  | File        | Function                        | What it does                                       |
|----|-------------|---------------------------------|----------------------------------------------------|
| 8  | HuffmanTree | `buildFromFrequencies()`        | merge the two smallest nodes until one root remains|
| 9  | HuffmanTree | `generateCodes()`               | recursion: left = 0, right = 1					  |
| 10 | CodeTable   | `set(byte, code)` / `get(byte)` | Store and fetch the code of a byte                 |
| 11 | HuffmanTree | `buildFromCodes()`              | Rebuild the tree from saved codes (for decoding)   |

# Phase 3: Bits and files

| #  | File       | Function                              | What it does                                   |
|----|------------|---------------------------------------|------------------------------------------------|
| 12 | ByteBuffer | `add(byte)` + grow                    | Growable array that doubles when full          |
| 13 | BitIO      | `BitWriter::writeBit()` / `flush()`   | Pack bits into bytes, pad the last byte with 0 |
| 14 | BitIO      | `BitReader::readBit()` / `bitsLeft()` | Read bits one by one                           |
| 15 | FileUtils  | `readFile()` / `writeFile()`          | Read and write a whole binary file             |
| 16 | CodeFile   | `writeCodeFile()` / `readCodeFile()`  | Save and load the .cod text file               |


# Phase 4: Putting it together

| #  | File       | Function           | What it does                                        |
|----|------------|--------------------|-----------------------------------------------------|
| 17 | Compressor | `encodeRound()`    | One compression pass: count, tree, codes, bits      |
| 18 | Compressor | `decodeRound()`    | One decompression pass: rebuild tree, read bits     | 
| 19 | Compressor | `compressFile()`   | Run the rounds, keep a round only if it saves space |
| 20 | Compressor | `decompressFile()` | Restore the original file from .com + .cod          |
| 21 | Compressor | `showTable()`      | Print the codes of a compressed file                |
| 22 | main.cpp   | `main()`           | Command line options or the 1 to 4 menu             |

