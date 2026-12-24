// FilePicker.h
#pragma once
// path      : the char array that receives the chosen file path
// size      : size of that array (use MAX_PATH_LEN)
// onlyCom   : true  -> the window starts on "Compressed files (*.com)"
//             false -> the window starts on "All files (*.*)"
// returns true if the user chose a file, false if the user pressed Cancel
bool pickFile(char* path, int size, bool onlyCom);
