# 01084 — Celebrity

Source: https://judge.hkoi.org/task/01084 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are n people in the room, and each person either knows or does not know another person. A person is called a celebrity if everybody else knows him/her, but he/she does not know anybody else. It is guaranteed that there is exactly one celebrity among them.

There is a judge who knows the relationship of all the people. However, he will only give you the answer of a query "Q x y". For example, if the answer is 1, person x knows person y; if the answer is 0, person x does not know person y.

To find out who the celebrity is, you are allowed to ask the judge less than 1.5n questions. You are not allowed to ask the judge any question after you output the answer. Your program will interact with the judge.

## Input

The first line of the input is n. The following is the interaction between your program and the judge. In order to ask the judge a question, print "Q x y" (without quotes), where x and y are the numbers of the person. The judge will then give the answer in the next line, which is either 0 or 1. When you have identified the celebrity, print "A i", where i is the number of the celebrity.

## Output

Your program should interact with the judge as described above, and output the answer in the above format.

## Samples

Sample interaction:
```
2
Q 1 2
1
A 2
```

## Constraints

1 ≤ n ≤ 1000.

## Subtasks

- Subtask 1 (20 points): n ≤ 5
- Subtask 2 (80 points): n ≤ 1000

## Notes

This is an interactive task. The archived program keeps one candidate and challenges it against each other person once: asking "Q cand i" eliminates cand when the answer is 1 (a celebrity knows nobody) and eliminates i when the answer is 0 (a celebrity is known by everybody). The celebrity is never eliminated, so after n − 1 questions the surviving candidate is the celebrity — within the limit of less than 1.5n questions. Output is flushed after every query.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
