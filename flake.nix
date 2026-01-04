{
  description = "Reproducible C++ dev shell with Clang and CMake";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      pkgs = nixpkgs.legacyPackages."x86_64-linux";
    in 

    {
      devShells."x86_64-linux".default = pkgs.mkShell {
      stdenv = pkgs.clangStdenv; #using clang

      nativeBuildInputs = with pkgs; [
        cmake
        clang
        clang-tools
        pkg-config
        sfml
        xorg.libXrandr
        xorg.libXcursor
        xorg.libXi
        udev
        flac
        libvorbis
        freetype
        mesa
        libGL
      ];

      shellHook = ''
        export CC=clang
        export CXX=clang++
      '';
    };
  };
}

