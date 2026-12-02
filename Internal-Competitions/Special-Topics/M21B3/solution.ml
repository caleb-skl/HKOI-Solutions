let toggle l =
  let rec go i = function
    | [] -> []
    | x :: xs -> (if i mod 2 = 1 then -x else x) :: go (i + 1) xs
  in
  go 0 l
;;

(* don't touch the code below *)
let read_ints () =
  let line = read_line () in
  if line = "" then []
  else line |> String.split_on_char ' ' |> List.rev_map int_of_string |> List.rev
in
let l = read_ints () in
toggle l |> List.map Int.to_string |> String.concat " " |> print_endline
