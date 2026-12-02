let exclude l exc =
  let rec go i l exc =
    match l, exc with
    | [], _ -> []
    | x :: xs, e :: es when i = e -> go (i + 1) xs es
    | x :: xs, _ -> x :: go (i + 1) xs exc
  in
  go 1 l exc
;;

(* don't touch the code below *)
let read_ints () =
  let line = read_line () in
  if line = "" then []
  else line |> String.split_on_char ' ' |> List.rev_map int_of_string |> List.rev
in
let l = read_ints () in
let exc = read_ints () in
exclude l exc |> List.map Int.to_string |> String.concat " " |> print_endline
