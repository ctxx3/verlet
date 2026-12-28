<p align="center">
  <img src="assets/banner.png" alt="verlet" width="100%">
      a very pretty and inefficient way to heat up your room
</p>

## What is it?

a small 2D physics project written in C++23 and [SFML]. It uses [verlet integration] and was heavily inspired by [this video][inspiration]

## Build

you need CMake 3.24+, git and a C++23 compiler. SFML is downloaded automatically, on Linux you may also need [its dependencies][sfml-deps]

```sh
cmake -B build
cmake --build build
./build/verlet
```

## Contributing

this is a personal project, so I don't expect any contributions, but feel free to open an issue / PR

## License

Copyright (C) 2023-2026 ctx3

verlet is free software, licensed under [GPL-3.0-or-later](LICENSE)

[SFML]: https://www.sfml-dev.org
[verlet integration]: https://en.wikipedia.org/wiki/Verlet_integration
[sfml-deps]: https://www.sfml-dev.org/tutorials/3.0/getting-started/build-from-source/
[inspiration]: https://www.youtube.com/watch?v=lS_qeBy3aQI
