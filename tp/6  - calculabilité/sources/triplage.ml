type sommet = int
type arete = (sommet * sommet * sommet)
type trigraphe = arete list

(* Exemple du sujet. Numérotation des sommets:
  0 - Peggy
  1 - Pascale
  2 - Pierre
  3 - Gabriel
  4 - George
  6 - Guilaine
  7 - Mériadec
  8 - Maxence
  9 - Miriam
*)
let ex : trigraphe = [ (0,3,7); (1,3,7); (2,5,9); (2,6,8); (1,6,8) ]

type litteral = int
type clause = litteral list
type fnc = clause list

let reduc_fnc (g: trigraphe) : fnc = [] (* TODO *)

let to_dimacs (fichier : string) (phi : fnc) = () (* TODO *)

let _ =
  let reduction = reduc_fnc ex in
  to_dimacs "ex_triplage_equipes.txt" reduction;
  Printf.printf "\nFin du programme\n"