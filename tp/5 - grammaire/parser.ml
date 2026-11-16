
type regexp =
  | Vide
  | Lettre of char
  | Union of regexp*regexp
  | Concat of regexp*regexp
  | Etoile of regexp;;

type lexem = V | L of char | U | E | Pg | Pd;;

let est_alphanumeric (c:char)
  :bool=
  let v = Char.code c in
    48 <= v && v <= 57 ||
    65 <= v && v <= 90 ||
    97 <= v && v <= 122;;

let classer (c:char)
  :lexem=
  match c with
    | '-' -> V
    | c when est_alphanumeric c -> L c
    | '|' -> U
    | '*' -> E
    | '(' -> Pg
    | ')' -> Pd
    | _ -> failwith "Caractère␣invalide";;

let lexeur (s:string)
  :lexem list=
  let convert s = List.init (String.length s) (String.get s) in
    List.map classer (List.filter (
      fun c -> c<>' '
    ) (convert s));;

(*
S -> CUS | C
C -> KC | K
K -> KE | P
P -> V | L | P_gSP_d

on introduit
K' -> EK' | V
K -> PK'
*)

exception SyntaxError of string;;

let rec parseur_p (l:lexem list)
  :regexp * lexem list=
  match l with
  | V::t -> Vide, t
  | (L c)::t -> (Lettre c), t
  | Pg::t -> let (r,t) = parseur_s t in
    begin match t with
    | Pd::t -> r,t
    | _ -> raise @@ SyntaxError "Parenthèse fermante attendue" end
  | _ -> raise @@ SyntaxError "Ce n'est pas un charactère valide"
and parseur_k' (e:regexp) (l:lexem list)
  :regexp * lexem list=
  match l with
  | E::t -> parseur_k' (Etoile e) t
  | _ -> e,l
and parseur_k (l:lexem list)
  :regexp * lexem list=
  let (r,t) = parseur_p l in
  parseur_k' r t
and parseur_c (l:lexem list)
  :regexp * lexem list=
  let (r,t) = parseur_k l in
  match t with
  | V::_ | (L _)::_ | Pg::_ -> let (r',t) = parseur_c t in Concat (r,r'), t
  | [] | U::_ -> r,t
  | Pd::_ -> raise @@ SyntaxError "Parenthèse fermante inattendue"
  | E::_ -> raise @@ SyntaxError "Etoile inattendue"
and parseur_s (l:lexem list)
  :regexp * lexem list=
  let (r,t) = parseur_c l in
  match t with
  | U::t -> let (r',t) = parseur_s t in Union (r,r'), t
  | [] -> r,t
  | _ -> raise @@ SyntaxError "Syntax error"
;;

let parseur (l:lexem list)
  :regexp=
  let (r,t) = parseur_s l in
  match t with
  | [] -> r
  | _ -> failwith "Fin de fichier attendue"
;;

let full (s:string):regexp = s |> lexeur |> parseur;;



(*partie non fun*)

type 'a set = 'a list;;
type atmt = char set * int * int list * int list * ((int*char) list ref) array;;

let rec set_union (s1:'a set) (s2:'a set)
  :'a set=
  match s1 with
  | [] -> s2
  | h::t -> (if List.mem h s2 then [] else [h])@(set_union s2 t)
;;

let atmt_vide (alphabet:char list)
  :atmt=
  alphabet, 0, [], [], [||]
;;

let decale_atmt (a:atmt) (n:int)
  :atmt=
  let (al,st,ini,ter,map) = a in
  for i=0 to st do
    map.(i) := List.map (fun (j,c) ->
      (j+n,c)
    ) !(map.(i))
  done;
  (al,st+n,List.map (
    fun i->i+n
  ) ini,List.map (
    fun i->i+n
  ) ter,Array.init (n+st) (
    fun i-> if i>=n
      then map.(i-n)
      else ref []
  ))
;;

let atmt_lettre (c:char)
  :atmt=
  [c], 2, [0], [1], [|ref [(1,c)]; ref []|]
;;

let atmt_union (a:atmt) (b:atmt)
  :atmt=
  let (ala,sta,inia,tera,mapa) = a in
  let (alb,stb,inib,terb,mapb) = decale_atmt b in
  let alr = set_union ala alb in
  let str = sta+stb+2 in
;;

let atmt_concat (a:atmt) (b:atmt)
  :atmt=
  a
;;

let atmt_etoile (a:atmt)
  :atmt=
  let (al,st,ini,ter,map) = a in
  List.iter (fun i->
    List.iter (fun t->
      map.(i) := (t,'-')::(!(map.(i)))
    ) ter
  ) ini;
  (al,st,ini,ini,map)
;;

let rec exp2atmt (e:regexp)
  :atmt=
  match e with
  | Vide -> atmt_vide []
  | Lettre c -> atmt_lettre c
  | Union (e_,e__) -> atmt_union (exp2atmt e_) (exp2atmt e__)
  | Concat (e_,e__) -> atmt_concat (exp2atmt e_) (exp2atmt e__)
  | Etoile e_ -> e_ |> exp2atmt |> atmt_etoile
;;


let meme (s1:string) (s2:string)
  :bool=
  false
;;






