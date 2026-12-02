# J211 Paint Shop

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J211). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Seven paint colours are sold in 1-litre cans at given prices. Some colours can also be mixed: cyan + magenta → 2 blue, magenta + yellow → 2 red, cyan + yellow → 2 green, and five recipes produce 3 black (cyan + magenta + yellow; red + green + blue; cyan + 2 red; magenta + 2 green; yellow + 2 blue). Find the minimum cost to obtain at least N litres of a given colour (N ≤ 10⁵).

## Answer

For red, green and blue, the cheapest way to obtain at least v litres has a closed form: (v div 2)·min(mix cost, 2·price) + (v mod 2)·min(price, mix cost) — fill with mixes or direct pairs, plus at most one odd litre. Black's five routes consume red/green/blue only through those "at least" functions evaluated at (t_c + 2t_route), whose parity depends only on t_c, the number of red+green+blue batches. So with u_X = min(mix_X, 2·price_X) and w_X = min(price_X, mix_X), every black route becomes a 3-litre batch with a linear cost (cyan + 2 red costs pC + u_R per batch, and so on), except the red+green+blue route, whose t batches cost (t div 2)(u_R + u_G + u_B) + (t mod 2)(w_R + w_G + w_B). The optimum over the total batch count T and t_c is found by scanning T and trying the extreme t_c values of each parity (the cost is linear in t_c within a parity class); any deficit below N is bought directly.

Validation: all three samples reproduce, and 120 random small cases agree with an exact integer-programming model of the purchase/mixing system. Nothing was submitted to the judge; solutions are written and tested locally only.
