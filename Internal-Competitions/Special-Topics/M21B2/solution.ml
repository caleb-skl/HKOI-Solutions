let rec generate n =
  let buf = Buffer.create (1 lsl n) in
  let rec build k =
    if k = 1 then Buffer.add_char buf 'a'
    else begin
      build (k - 1);
      Buffer.add_char buf (Char.chr (Char.code 'a' + k - 1));
      build (k - 1)
    end
  in
  build n;
  Buffer.contents buf
;;

(* don't touch the code below *)
read_int () |> generate |> print_endline
