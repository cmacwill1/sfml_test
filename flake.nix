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

      nativeBuildInputs = [
        pkgs.cmake
        pkgs.clang
        pkgs.clang-tools
      ];

      shellHook = ''
        export CC=clang
        export CXX=clang++
      '';
    };
  };
}

