# M19A5 Polyglot

Source: Internal Competitions / Brain Teasers — M19A5 Polyglot (2019 April Fool's Contest, author microtony). 1 s / 256 MB.

## Problem — as printed

Input: "A sentence in some language. It will contain only letters, spaces, and punctuation marks." Output: "Output the input sentence in English." Nothing else is specified.

## Why this is filed documentation-only

The eight samples contradict the printed output rule and instead form translation chains in which each output is the next input: romanised Korean → Korean script → English ("Is there a rice cooker that helps me?"); romanised Cantonese (Jyutping) → Chinese → English ("I want a rice cooker."); French → Chinese → English ("I would like a rice cooker, please."); English → Chinese → English ("I'd like to buy a rice cooker."). Samples 1, 3, 5 and 7 output Korean or Chinese, not the English the statement demands.

No program can translate arbitrary sentences between unspecified languages — that is not a computable specification — and the page gives no fixed sentence list, no language list and no detection rule. The task is a joke whose "solution" would be a general machine-translation system; it is documented here rather than solved, in line with the archive's treatment of other tasks whose defining specification does not exist on the page.
