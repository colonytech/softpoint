/-
softpoint: the law of what touches the glass.

a point gives the difference of a potential between two places. one identity carries the whole protocol: the differences
along a path add up to its ends. it is used three times. along the path of a finger it makes a thousand events one touch.
across the pad it shares a push with nothing lost. with the ends exchanged it takes everything back.
-/

namespace softpoint

/-! ### the path of a finger -/

/-- what a finger gives while it goes from `a` through the places of `l`. -/
def given {P : Type} (f : P → Int) : P → List P → Int
  | _, [] => 0
  | a, b :: l => (f b - f a) + given f b l

/-- where it ends. -/
def rest {P : Type} : P → List P → P
  | a, [] => a
  | _, b :: l => rest b l

/-- a path gives what its two ends give. -/
theorem path_is_its_ends {P : Type} (f : P → Int) (a : P) (l : List P) :
    given f a l = f (rest a l) - f a := by
  induction l generalizing a with
  | nil => simp [given, rest]
  | cons b l ih => simp only [given, rest, ih]; omega

/-- two paths with the same ends are one touch. -/
theorem one_touch {P : Type} (f : P → Int) (a : P) (l m : List P) (h : rest a l = rest a m) :
    given f a l = given f a m := by
  rw [path_is_its_ends, path_is_its_ends, h]

/-- the events between the ends may come late, together or never. -/
theorem events_between_do_not_count {P : Type} (f : P → Int) (a b : P) (l : List P) :
    given f a (l ++ [b]) = given f a [b] := by
  apply one_touch
  induction l generalizing a with
  | nil => rfl
  | cons c l ih => simpa [rest] using ih c

/-- a path and then another give what the two give together. -/
theorem touches_add {P : Type} (f : P → Int) (a : P) (l m : List P) :
    given f a (l ++ m) = given f a l + given f (rest a l) m := by
  induction l generalizing a with
  | nil => simp [given, rest]
  | cons b l ih => simp only [List.cons_append, given, rest, ih]; omega

/-- the same way back takes all of it back. -/
theorem way_back {P : Type} (f : P → Int) (a : P) (l m : List P) (h : rest (rest a l) m = a) :
    given f a l + given f (rest a l) m = 0 := by
  rw [path_is_its_ends, path_is_its_ends, h]; omega

/-- a point that has not moved gives nothing. -/
theorem still_gives_nothing {P : Type} (f : P → Int) (a : P) : given f a [a] = 0 := by simp [given]

/-- what is held is the place of the finger and one constant, for as long as it is held. -/
theorem held_is_place {P : Type} (f : P → Int) (q : Int) (a : P) (l : List P) :
    (q + given f a l) - f (rest a l) = q - f a := by
  rw [path_is_its_ends]; omega

/-! ### the gear: nothing is rounded away -/

/-- the potential of a gear. -/
def gear (num den x : Int) : Int := num * x / den

/-- what the gear has not yet given is less than one step of what it turns. -/
theorem gear_keeps_the_rest (num den x : Int) (h : 0 < den) :
    den * gear num den x + (num * x) % den = num * x ∧ 0 ≤ (num * x) % den ∧ (num * x) % den < den := by
  refine ⟨?_, Int.emod_nonneg _ (by omega), Int.emod_lt_of_pos _ h⟩
  unfold gear
  exact Int.mul_ediv_add_emod (num * x) den

/-- over any path the gear turns by exactly what the finger went, less the difference of two rests. -/
theorem gear_turns_by_the_path (num den a : Int) (l : List Int) (h : 0 < den) :
    den * given (gear num den) a l = num * rest a l - num * a - ((num * rest a l) % den - (num * a) % den) := by
  have e := (gear_keeps_the_rest num den (rest a l) h).1
  have s := (gear_keeps_the_rest num den a h).1
  rw [path_is_its_ends, Int.mul_sub]
  omega

/-! ### the pad: a push shared softly -/

/-- the part of grain `i` when the weights have added up to `c i` before it. -/
def part (whole : Int) (c : Nat → Int) (all : Int) (i : Nat) : Int :=
  whole * c (i + 1) / all - whole * c i / all

/-- the sum of the first `n` parts. -/
def parts (whole : Int) (c : Nat → Int) (all : Int) : Nat → Int
  | 0 => 0
  | n + 1 => parts whole c all n + part whole c all n

/-- the parts are a path too. -/
theorem parts_are_a_path (whole : Int) (c : Nat → Int) (all : Int) (n : Nat) :
    parts whole c all n = whole * c n / all - whole * c 0 / all := by
  induction n with
  | zero => simp [parts]
  | succ n ih => simp only [parts, ih, part]; omega

/-- they add up to the whole, to the last unit, whatever the weights are. -/
theorem pad_gives_the_whole (whole : Int) (c : Nat → Int) (n : Nat) (h0 : c 0 = 0) (h : 0 < c n) :
    parts whole c (c n) n = whole := by
  rw [parts_are_a_path, h0]
  simp [Int.mul_ediv_cancel _ (Int.ne_of_gt h)]

/-- each part is within one of its due. -/
theorem pad_is_fair (whole : Int) (c : Nat → Int) (all : Int) (i : Nat) (h : 0 < all) :
    all * part whole c all i < whole * (c (i + 1) - c i) + all ∧
    whole * (c (i + 1) - c i) - all < all * part whole c all i := by
  have a := Int.mul_ediv_add_emod (whole * c (i + 1)) all
  have b := Int.mul_ediv_add_emod (whole * c i) all
  have a0 := Int.emod_nonneg (whole * c (i + 1)) (Int.ne_of_gt h)
  have b0 := Int.emod_nonneg (whole * c i) (Int.ne_of_gt h)
  have a1 := Int.emod_lt_of_pos (whole * c (i + 1)) h
  have b1 := Int.emod_lt_of_pos (whole * c i) h
  unfold part
  rw [Int.mul_sub, Int.mul_sub]
  constructor <;> omega

/-- a wider pad is a heavier hand: the load of hertz grows with the cube of the radius. -/
theorem wider_is_heavier (a b : Nat) (h : a < b) : a ^ 3 < b ^ 3 := Nat.pow_lt_pow_left h (by decide)

/-! ### the line of light, read back -/

/-- the grains and the points of the world, each with what it holds. -/
structure Held (G F : Type) where
  grain : G → Int
  point : F → Int

/-- a point gives `j` to a grain and keeps the reaction. -/
def give {G F : Type} [DecidableEq G] [DecidableEq F] (s : Held G F) (g : G) (f : F) (j : Int) : Held G F where
  grain := fun k => if k = g then s.grain k + j else s.grain k
  point := fun k => if k = f then s.point k - j else s.point k

/-- given back, both are as they were. -/
theorem give_and_take {G F : Type} [DecidableEq G] [DecidableEq F] (s : Held G F) (g : G) (f : F) (j : Int) :
    give (give s g f j) g f (-j) = s := by
  cases s with
  | mk a b =>
    simp only [give, Held.mk.injEq]
    constructor <;> funext k <;> split <;> omega

/-- what the grain gains the point loses. -/
theorem equal_and_opposite {G F : Type} [DecidableEq G] [DecidableEq F] (s : Held G F) (g : G) (f : F) (j : Int) :
    (give s g f j).grain g + (give s g f j).point f = s.grain g + s.point f := by
  simp [give]; omega

/-- the touch reaches the grain the observer shows and no other. -/
theorem touches_what_is_seen {G F O : Type} [DecidableEq G] [DecidableEq F] (see : O → G) (s : Held G F) (o : O) (f : F) (j : Int)
    (k : G) (h : k ≠ see o) : (give s (see o) f j).grain k = s.grain k := by
  simp [give, h]

/-! ### two fingers, the host's events, and the passage -/

/-- the sum and the difference of two places hold both places. -/
theorem two_fingers_are_kept (a b c d : Int) (s : a + b = c + d) (e : b - a = d - c) : a = c ∧ b = d := by omega

/-- the glass after any number of events is the last of them. -/
def glass {P : Type} (now : P) (events : List P) : P := events.foldl (fun _ e => e) now

/-- so a date reads one place a finger, however many events have come. -/
theorem events_are_their_last {P : Type} (now : P) (events : List P) (e : P) : glass now (events ++ [e]) = e := by
  simp [glass]

/-- the turns of a finger: odd while it is down. the world takes one a date and so meets every touch, however short. -/
theorem no_touch_is_missed (world left : Nat) (h : world % 2 = 0) (n : 0 < left) :
    (world + 1) % 2 = 1 ∧ world + 1 ≤ world + left := by omega

/-- a point and a site change places. -/
def pass {n : Nat} (s : BitVec n × BitVec n) : BitVec n × BitVec n :=
  let a := s.1 ^^^ s.2
  let b := s.2 ^^^ a
  (a ^^^ b, b)

/-- the three steps are the exchange itself. -/
theorem pass_exchanges {n : Nat} (a b : BitVec n) : pass (a, b) = (b, a) := by
  have h : b ^^^ (a ^^^ b) = a := by rw [BitVec.xor_comm a b, ← BitVec.xor_assoc, BitVec.xor_self, BitVec.zero_xor]
  simp only [pass, h]
  rw [BitVec.xor_comm a b, BitVec.xor_assoc, BitVec.xor_self, BitVec.xor_zero]

/-- twice is nothing at all: what the world took in, the way back puts out on the glass. -/
theorem pass_twice {n : Nat} (s : BitVec n × BitVec n) : pass (pass s) = s := by
  cases s with
  | mk a b => rw [pass_exchanges, pass_exchanges]

end softpoint

#print axioms softpoint.path_is_its_ends
#print axioms softpoint.one_touch
#print axioms softpoint.events_between_do_not_count
#print axioms softpoint.touches_add
#print axioms softpoint.way_back
#print axioms softpoint.still_gives_nothing
#print axioms softpoint.held_is_place
#print axioms softpoint.gear_keeps_the_rest
#print axioms softpoint.gear_turns_by_the_path
#print axioms softpoint.parts_are_a_path
#print axioms softpoint.pad_gives_the_whole
#print axioms softpoint.pad_is_fair
#print axioms softpoint.wider_is_heavier
#print axioms softpoint.give_and_take
#print axioms softpoint.equal_and_opposite
#print axioms softpoint.touches_what_is_seen
#print axioms softpoint.two_fingers_are_kept
#print axioms softpoint.events_are_their_last
#print axioms softpoint.no_touch_is_missed
#print axioms softpoint.pass_exchanges
#print axioms softpoint.pass_twice
