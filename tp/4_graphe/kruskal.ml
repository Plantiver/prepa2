

(*représentation de graphe*)

type graphe = (int*int) list array;;

let add_arrete g i j w=
  g.(i) <- (j,w)::g.(i);
  g.(j) <- (i,w)::g.(j)
;;

let init_graphe n =
  let r = Array.make n [] in
  for i=0 to n-2 do
    for j=i+1 to n-1 do
      if Random.bool ()
        then add_arrete r i j (Random.int 201)
        else ()
    done;
  done;
  r
;;

let vers_dot g =
print_string "graph G {\n\tnode [shape=point\n\t\tcolorscheme =paired12\n\t\twidth =0.4]\n";
Array.iteri (
  fun i l -> List.iter (
    fun (j,w) -> if i<j
                  then Printf.printf "\t%d -- %d [label=\"%d\", penwidth=4];\n" i j w
                  else ()
  ) l
) g;
print_string "}"
;;



(*structure unir trouver*)

(*first is parent, second is rank*)
type uf = (int*int) array;;

let init_uf n =
  Array.init n (fun i-> (i,0))
;;

let rec trouver_uf uf i =
  if fst uf.(i) = i then i
  else let r = trouver_uf uf (fst uf.(i)) in
    uf.(i) <- (r, snd uf.(i));
    r
;;

let unir_uf uf i j =
  let i = trouver_uf uf i in
  let j = trouver_uf uf j in
  let ri = snd uf.(i) in
  let rj = snd uf.(j) in
  if ri<rj
    then uf.(i) <-(j,0)
    else uf.(j) <- (i,0); uf.(i) <- (i, ri + Bool.to_int (ri=rj))
;;


(*tri des arrètes*)
type arrete = int*int*int;;

let collecter_arrete g =
  let r = ref [] in
  Array.iteri (
    fun i l -> List.iter (
      fun (j,w) -> if i<j
                    then r := (i,j,w)::!r
                    else ()
    ) l
  ) g;
  !r
;;

let rec tri_fusion l =
let divide l = 
  let rec aux l1 n1 l2 n2 = function
    | [] -> (l1,l2)
    | h::t when n1<n2 -> aux (h::l1) (n1+1) l2 n2 t
    | h::t            -> aux l1 n1 (h::l2) (n2+1) t
  in aux [] 0 [] 0 l
in
let rec fusion l1 l2 =
  match (l1,l2) with
  | ([],[]) -> []
  | (h::t,[]) | ([],h::t) -> h::t
  | ((i1,j1,w1)::t1,(i2,j2,w2)::t2) -> if w1<=w2
                                        then (i1,j1,w1)::(fusion t1 l2)
                                        else (i2,j2,w2)::(fusion l1 t2)
in
  let (l1,l2) = divide l in
  let l1 = tri_fusion l1 in
  let l2 = tri_fusion l2 in
  fusion l1 l2
;;


(*kruskal*)
let kruskal g =
  let uf = g |> Array.length |> init_uf in
  let rec aux = function
    | []         -> []
    | (i,j,_)::t -> if trouver_uf uf i = trouver_uf uf j
                      then aux t
                      else begin unir_uf uf i j; (i,j)::(aux t) end
  in g |> collecter_arrete |> tri_fusion |> aux
;;








