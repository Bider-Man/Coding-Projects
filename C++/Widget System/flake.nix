# flake.nix
{
  description = "Spider-Shell";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils}:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
      in {
        devShells.default = pkgs.mkShell {
          nativeBuildInputs = with pkgs; [
            cmake
            pkg-config
            gcc13
            gdb
            wayland
            wayland-protocols
            wayland-scanner
            libGL
            libxml2
            dbus
            nlohmann_json
            glfw
            glew
            imgui
            glm
          ];
          shellHook = ''
            echo "Spider Shell dev environment"
          '';
        };
      });
}
