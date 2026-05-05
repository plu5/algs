Example programs from Petzold Programming Windows 5e (1998) for reference.

Although the files are cpp, the aim is to stay close to the original, and the modifications that were made are listed at the top of each file.

See also https://github.com/recombinant/petzold-pw5e/ and https://github.com/yottaawesome/programming-windows-5th-edition

Support Petzold, who is still around writing stuff https://www.charlespetzold.com/books/

Usage
-----

**Reading and running the example programs:** You can either read the files on here, or download the simple launcher I have made to make it convenient to read and run the programs. The launcher lets you browse through the files to read the code, and run the resulting executable by pressing the "Run this program" button.

**Modifying the example programs:** If you want to be able to modify and experiment with the code, clone this repository.

Building
--------

On C++
------

The modifications to the code made are the minimum required to make it run as a modern Visual Studio C++ project. I have made no attempt to adapt it to modern C++ practices, and I leave that as an exercise to the reader. I think such a project would be pretty cool. Feel free to fork this repo and have a go.

TODO get rid of bits where i edited his commentary to have british spelling

2024-09-25 16:19 TODO launcher. and my idea is to have in the launcher maybe a textbox with the code of each file so you can read the code there if you want and a button to run it. doesn't need to have code formatting, maybe only make the comments in a different colour
(see head.cpp which is similar to how a launcher could be implemented)

2024-09-27 16:03 TODO remove linking commctl bc i will not include colors alt example that uses it. i think it didn't exist at the time petzold wrote this book.

2024-09-28 14:13 launcher: for the code, don't paint the text to screen, but rather use a text edit so that it can be highlighted and copied 

2024-09-28 14:35 maybe move all the files to a 'petzold' subdir so as to not confuddle it with the launcher stuff
