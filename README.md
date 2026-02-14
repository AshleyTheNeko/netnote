<div align="center">
  <h1>NETNOTE</h1>
  <p><strong>A simple tty shared space that can act as a notepad or whiteboard</strong></p>
  
  [![License](https://img.shields.io/github/license/AshleyTheNeko/netnote)](LICENSE)
  [![Last Commit](https://img.shields.io/github/last-commit/AshleyTheNeko/netnote)](https://github.com/AshleyTheNeko/netnote/commits)
</div>

## BUILD

The program is made in C, and only uses the standard lib. Therefore you only need `CMake`, `gcc`, and `glibc`

```bash
mkdir build
cd build
cmake ..
make
```

## USAGE

Server: `./server [port]`

Client: `./netnote <server_address> <server_port> [color]` [(ASCII color codes)](https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797)

## CONTROLS

- `tab`: Open color picker, `left/right arrow` and to cycle between choosing foreground and background, `up/down arrows` to cycle through the colors. `tab` or `enter` to quit the menu.
- `arrow keys`: Move arround the map.
- `escape`: close the program.
- `all the other keys`: write on the map, if not in color picker menu

## NOTES

I made this in 4 days to make sure I didn't forget how to code in C, after years of webdev. It is obviously filled with bugs, and not very optimised. But it was fun to make, and I was proud to finally send to my friends, yayy!

## TODO

- Fix terrain reading one line too much on top
- Dynamic map size (TERRAIN_SIZE packet + argument)
- Implement map save
- Handle terminal resize
- Indicate if choosing foreground or background (color the arrow?)
