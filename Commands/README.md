# How to use those commands
Those are the c source code for some custom commands i write (very light ones)

To use those commands system-wide, you need to compile them first, with the following :

```bash
gcc -Wall [filename].c -o [filename]
```

From here you have the choice

- Keep your system clean from shitass command, and run from the directory with `./[filename]`
- You put the command in your system-wide command folder: `sudo mv [filename] /usr/bin`. Then you can run it anywhere in the terminal by typing `[filename]`

### Note
By [filename] i speak of the command name. For exemple with 67.c : [filename] -> 67

### Also Note
<sub>Really i'm using this repo to learn how to do Makefile in the future, nothing really useful </sub>

### Also Also Note
For the DVD Command, please use this to compile, with all the flag :

```bash
gcc  tuxvd.cpp -o tuxvd -ggdb3 -O0 -Wall -lSDL2_image -lstdc++ -lm $(sdl2-config --libs --cflags)
```
