
exception Break;;

type graphe = bool array array;;
type coloration_partielle = (int array)*int;;
type coloration = int array;;

let racine (g:graphe)
  :coloration_partielle=
  Array.make (Array.length g) 0, 1
;;

let possible (g:graphe) (c:coloration_partielle)
  :bool=
  let k,d = c in
  let r = ref true in
  for i=0 to d-1 do
    if g.(d).(i) && k.(d)<>k.(i) then r:=false else ()
  done;
  !r
;;

let backtracking (g:graphe) (nb_couleur:int) (c:coloration_partielle)
  :coloration option=
  let k,d = c in
  let n = Array.length g in
  if d=n
    then
      if possible g c
        then Some(k)
        else None
    else
      let r = ref None in
      try
        for i=0 to nb_couleur-1 do
          let explo = Array.copy k in
          explo.(d) <- i;
          if possible g (explo,d+1)
            then
              begin
                match backtracking g nb_couleur (explo,d+1) with
                | Some(s) -> r:=Some(s); raise Break
                | None -> ()
              end
            else ()
        done; raise Break
      with Break -> !r
;;

type reine = int array;;

let possible (re:reine) (n:int) (i:int) (j:int)
  :bool=
  let r=ref true in
  for k=0 to i-1 do
          if re.(k)=j || re.(k)=j+k-i || re.(k)=j-k+i
            then r:=false
            else ()
        done;
  !r
;;

let reine_explo (re:reine) (n:int) (i:int)
  :reine option=
  if n=i
    then Some(re)
    else
      let r=ref None in
      for j=0 to n-1 do
        let possible = ref true in
        
        if !possible
          then
            let explo = Array.copy re in
            explo.(i)<-j;
            begin
              match reine_explo explo n (i+1) with
              | Some(s) -> r:=Some(s); raise Break
              | None -> ()
            end
          else ()
      done;
      !r
;;

let print_k_in_n (k:int) (n:int)
  :unit=
  
;;

let faire n =
  let r = reine_explo (Array.make n 0) n 0 in r
;;


(*===================================================*)
type entree = {
  limite: int;
  valeurs: int array;
  poids: int array
};;









