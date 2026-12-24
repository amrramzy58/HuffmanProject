# Huffman Compressor - testing folder

```
Huffman_Testing\
  samples\          18 input files (never modified by the tests)
  run_tests.ps1     automatic round-trip test
  README_TESTING.md this file
```

## 1. Automatic test

Open PowerShell in this folder and run (change the exe path if yours is different):

```powershell
.\run_tests.ps1 -Exe ..\DSAHuffmanRepo\DSAHuffmanRepo\build\DSA_HuffmanApplication.exe
```

If PowerShell refuses to run the script, run this once first: `Set-ExecutionPolicy -Scope Process Bypass`

For every file it: copies it to `work\`, compresses, deletes the copy, decompresses, and compares the SHA256 of the result with the original.
Expected: **Passed: 18   Failed: 0**

## 2. Expected .com sizes

| File | What it tests | Original | .com |
| --- | --- | --- | --- |
| 01_abracadabra.txt | the classic example: a=0 b=110 r=111 c=100 d=101 | 11 | 3 |
| 02_one_symbol.txt | only one distinct byte (its code is "0") | 20 | 3 |
| 03_one_byte.txt | smallest non-empty file | 1 | 1 |
| 04_empty.txt | empty file | 0 | 0 |
| 05_Data_Structure_notes.txt | messy lecture notes, English + symbols | 652 | 385 |
| 06_Barcelona_1899.txt | short English article with accents (UTF-8) | 638 | 371 |
| 07_Graphic_Design_brief.txt | a client brief: lists, hex colours, punctuation | 843 | 494 |
| 08_chat_mix_franco.txt | chat in Franco-Arab (Arabic written in English letters) | 462 | 261 |
| 09_arabic_mixed.txt | Arabic text mixed with English words | 525 | 286 |
| 10_students_grades.csv | CSV table: 120 random student rows | 5164 | 3286 |
| 11_app_log.log | app log: 150 lines with timestamps and random ids | 8635 | 5496 |
| 12_long_mixed_text.txt | long text built from random sentences | 4086 | 2170 |
| 13_My Notes - Barcelona 1899.txt | a file name with spaces and a dash | 393 | 206 |
| 14_windows_crlf.txt | Windows line endings (CRLF) | 1712 | 997 |
| 15_all_256_bytes.bin | every byte value once: no gain possible | 256 | 256 |
| 16_random_2000.bin | random bytes: almost no gain | 2000 | 1985 |
| 17_zeros_5000.bin | one byte value repeated: huge gain | 5000 | 79 |
| 18_skewed.txt | very uneven frequencies (500/100/20/5/1) | 626 | 98 |

The `.cod` size is not in the table because it also stores the file name, so it changes with the name and the path.
For small files the `.com` + `.cod` together are bigger than the original: that is normal, the code table is the price of decoding.
Text files (notes, CSV, logs) shrink to roughly 50-65 percent. Random and "all bytes" files cannot shrink, so ~100 percent is correct.

## 3. Manual tests with the menu

Run the exe with no arguments and try:

| Menu steps | Expected |
| --- | --- |
| 1, then 1 (pick in a window), choose a sample | compresses, creates `.com` and `.cod` next to the file |
| 2, then 1, choose the `.com` | the window starts on the `.com` filter, the file is restored |
| 1, then 1, press Cancel | "No file was chosen." and back to the main menu |
| 1, then 2, paste a path (even with quotes) | quotes are removed, compresses |
| 3, then 2, paste a path | prints the frequency table and the codes, creates nothing |
| 1, then 9 | "Wrong choice !" and back to the main menu |
| 7 | "Wrong choice !" |
| 4 | exits |

## 4. Error tests (command line)

Run these from the folder that holds the exe (the files are made in `work\` by the automatic test, or just use any copy).

| Command | Expected message |
| --- | --- |
| `.\DSA_HuffmanApplication.exe -c nothere.txt` | `Error: cannot read the file "nothere.txt"` |
| delete `x.txt.cod`, then `-d x.txt.com` | `Error: code file not found: x.txt.cod` |
| put the text `garbage` inside `x.txt.cod`, then `-d x.txt.com` | `Error: not a valid .cod file (bad header)` |
| `.\DSA_HuffmanApplication.exe -x file.txt` | `Error: unknown command "-x"` and the usage text |
| `.\DSA_HuffmanApplication.exe -c` | `Error: missing file name.` and the usage text |

Every error must give exit code 1 and must never crash.
