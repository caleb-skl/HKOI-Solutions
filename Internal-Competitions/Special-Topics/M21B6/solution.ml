let next_permutation l =
  let a = Array.of_list l in
  let n = Array.length a in
  let i = ref (n - 2) in
  while !i >= 0 && a.(!i) > a.(!i + 1) do decr i done;
  if !i < 0 then None
  else begin
    let j = ref (n - 1) in
    while a.(!j) < a.(!i) do decr j done;
    let t = a.(!i) in a.(!i) <- a.(!j); a.(!j) <- t;
    let lo = ref (!i + 1) and hi = ref (n - 1) in
    while !lo < !hi do
      let t = a.(!lo) in a.(!lo) <- a.(!hi); a.(!hi) <- t;
      incr lo; decr hi
    done;
    Some (Array.to_list a)
  end
;;

(* don't touch the code below *)
let read_ints () =
  read_line () |> String.split_on_char ' ' |> List.rev_map int_of_string
  |> List.rev
in
let l = read_ints () in
let res = next_permutation l in
match res with
| Some x -> x |> List.map Int.to_string |> String.concat " " |> print_endline
| None -> print_endline "None"
