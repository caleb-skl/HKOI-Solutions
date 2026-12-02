let game l1 l2 n =
  let a1 = Array.of_list l1 and a2 = Array.of_list l2 in
  let m1 = Array.length a1 and m2 = Array.length a2 in
  let rec gcd a b = if b = 0 then a else gcd b (a mod b) in
  let period = m1 / gcd m1 m2 * m2 in
  let beats x y =
    (x = 'R' && y = 'S') || (x = 'S' && y = 'P') || (x = 'P' && y = 'R')
  in
  let win_at i = if beats a1.(i mod m1) a2.(i mod m2) then 1 else 0 in
  let per = ref 0 in
  for i = 0 to period - 1 do per := !per + win_at i done;
  let full = n / period and rem = n mod period in
  let tail = ref 0 in
  for i = 0 to rem - 1 do tail := !tail + win_at i done;
  full * !per + !tail
;;

(* don't touch the code below *)
let read_l () = read_line () |> String.to_seq |> List.of_seq in
let l1 = read_l () in
let l2 = read_l () in
let n = read_int () in
game l1 l2 n |> print_int |> print_newline
