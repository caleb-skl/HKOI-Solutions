# J231 Bubble Tea Shop

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J231). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Compute the total price of one bubble tea order: the base price of the chosen tea, plus a surcharge for the ice level, a surcharge for the sugar level, and the prices of the added toppings, with duplicate toppings charged only once.

## Answer

Direct table lookup: teas cost 15/15/15/18/18/18/20/20/30/30 by index; ice adds 0/2/3 for Normal / Less Ice / No Ice; sugar adds 0/1/2/4 for 100% / 50% / 30% / 0%; toppings cost 4 (Pearl, Pudding), 5 (Aloe, Agar), 6 (Grass Jelly, Lychee Jelly, Coffee Jelly) or 7 (Red Beans, Crystal Jelly Ball), deduplicated via a set. The toppings line is split on ", " since topping names contain spaces but never commas.

Validation: all four samples reproduce exactly. Nothing was submitted to the judge; solutions are written and tested locally only.
