(* Calculate mean, median, and mode using a functional style *)

let mean (nums : int list) : float =
  match nums with
  | [] -> nan
  | _ ->
      let sum, count =
        List.fold_left (fun (s, c) x -> (s + x, c + 1)) (0, 0) nums
      in
      float_of_int sum /. float_of_int count

let median (nums : int list) : float =
  match nums with
  | [] -> nan
  | _ ->
      let sorted = List.sort compare nums in
      let len = List.length sorted in
      if len mod 2 = 1 then
        float_of_int (List.nth sorted (len / 2))
      else
        let a = List.nth sorted (len / 2 - 1) in
        let b = List.nth sorted (len / 2) in
        ((float_of_int a +. float_of_int b) /. 2.0)

(* Build a frequency map *)
let frequency_map (nums : int list) : (int * int) list =
  List.fold_left
    (fun acc x ->
      let count = try List.assoc x acc with Not_found -> 0 in
      let acc_no_x = List.remove_assoc x acc in
      (x, count + 1) :: acc_no_x)
    [] nums

let modes (nums : int list) : int list =
  match nums with
  | [] -> []
  | _ ->
      let freqs = frequency_map nums in
      let max_count =
        List.fold_left (fun m (_, c) -> max m c) 0 freqs
      in
      freqs
      |> List.filter (fun (_, c) -> c = max_count)
      |> List.map fst

let () =
  let numbers = [10; 2; 38; 23; 38; 23; 21] in
  let m = mean numbers in
  let med = median numbers in
  let ms = modes numbers in

  print_endline "Input list: 10 2 38 23 38 23 21";
  Printf.printf "Mean: %.2f\n" m;
  Printf.printf "Median: %.2f\n" med;
  print_string "Mode(s): ";
  List.iter (fun x -> Printf.printf "%d " x) ms;
  print_newline ()
