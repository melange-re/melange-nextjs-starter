{
  description = "Next.js + Melange example";

  inputs.nixpkgs.url = "github:nix-ocaml/nix-overlays";

  outputs = { self, nixpkgs }:
    let
      forAllSystems = f:
        nixpkgs.lib.genAttrs nixpkgs.lib.systems.flakeExposed (
          system:
          let
            pkgs = nixpkgs.legacyPackages.${system}.extend (
              _self: super: {
                ocamlPackages = super.ocaml-ng.ocamlPackages_5_2;
              }
            );
          in
          f pkgs
        );
    in
    {
      devShells = forAllSystems (pkgs: {
        default = pkgs.mkShell {
          dontDetectOcamlConflicts = true;
          packages =
            (with pkgs; [
              nodejs_latest
              yarn
              process-compose
            ])
            ++ [
              pkgs.ocamlPackages.ocaml
              pkgs.ocamlPackages.findlib
              pkgs.ocamlPackages.dune_3
              pkgs.ocamlPackages.melange
              pkgs.ocamlPackages.reason
              pkgs.ocamlPackages.reason-react
              pkgs.ocamlPackages."reason-react-ppx"
              pkgs.ocamlPackages.ocaml-lsp
              pkgs.ocamlPackages.ocamlformat
            ];
        };
      });
    };
}
