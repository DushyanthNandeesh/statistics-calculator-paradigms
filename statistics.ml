module IntMap = Map.Make(Int)

let mean xs =
  List.fold_left (fun total x -> total +. float_of_int x) 0.0 xs
  /. float_of_int (List.length xs)

let median xs =
  let sorted = List.sort compare xs in
  let n = List.length sorted in
  if n mod 2 = 1 then float_of_int (List.nth sorted (n / 2))
  else (float_of_int (List.nth sorted (n / 2 - 1)) +.
        float_of_int (List.nth sorted (n / 2))) /. 2.0

let mode xs =
  let counts = List.fold_left (fun m x ->
    let count = Option.value (IntMap.find_opt x m) ~default:0 in
    IntMap.add x (count + 1) m) IntMap.empty xs in
  let best = IntMap.fold (fun _ n b -> max n b) counts 0 in
  IntMap.bindings counts
  |> List.filter (fun (_, n) -> n = best)
  |> List.map fst

let () =
  try
    let xs = Array.to_list Sys.argv |> List.tl |> List.map int_of_string in
    if xs = [] then (prerr_endline "Enter at least one integer."; exit 1);
    Printf.printf "Mean: %.2f\n" (mean xs);
    Printf.printf "Median: %.2f\n" (median xs);
    Printf.printf "Mode: %s\n"
      (String.concat " " (List.map string_of_int (mode xs)))
  with Failure _ -> prerr_endline "Invalid integer."; exit 1
