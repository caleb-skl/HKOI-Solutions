# 10001 — Data, Data, Everywhere

Source: https://judge.hkoi.org/task/10001 · Time limit: 60.000 s · Memory limit: 128 MB

## Problem

Have you ever wondered how data is stored in a computer? Well, in this problem, we are going to simulate a simple database system. A database is a collection of records. Each record has a number of fields, each of which has a name and a value. The value of a field is a sequence of lines of text. A record can have any number of fields, and a field can have any number of lines of text. The names of the fields are strings of letters, digits and hyphens, and they are case-sensitive. The names of the records are strings of letters, digits and hyphens, and they are case-sensitive. The fields in a record are distinct, and the records in a database are distinct. The database is initially empty.

Your task is to implement a database system that supports the following commands:

- append record-list field-list — Add the text after the command to the end of the specified field. The text after the command is a sequence of lines, terminated by a single line containing a single dot. The text may be empty. If the specified record or field does not exist, create it. If the record or field already exists, append the text to the end of the field.
- show record-list field-list — Show the specified records and fields. The records and fields are shown in lexicographical order. For each record, show the record name, then for each field, show the field name, then the contents of the field. If a field does not exist, show 'NO DATA' instead of the contents. If a record does not exist, show 'NO DATA' instead of the record. The records and fields are shown in the order specified in the record-list and field-list, except that '*' means all records or fields, in which case they are shown in lexicographical order.
- rem record-list field-list — Remove the specified fields from the specified records. If a record has no fields left, remove the record.
- delete record-list field-list — Delete the specified records or fields. If the field-list is '*', delete the specified records. Otherwise, delete the specified fields from the specified records. If a record has no fields left, remove the record.
- done — Terminate the program.

The record-list and field-list are comma-separated lists of record names and field names, respectively. '*' means all records or fields. A record-list or field-list can contain at most 10 names.

## Input

The input is a sequence of commands, terminated by the 'done' command. The input file is at most 100000 lines long. Each line is at most 1000 characters long.

## Output

For each 'show' command, output the result of the command. The output for each 'show' command is a sequence of lines, terminated by a single line containing a single dot. For each record, show the record name, then for each field, show the field name, then the contents of the field. If a field does not exist, show 'NO DATA' instead of the contents. If a record does not exist, show 'NO DATA' instead of the record.

## Samples

Sample 1 input:
```
append team-bar prob-b
1400 Accepted.
.
append team-foo prob-a
1305 Wrong answer.
.
show team-foo,team-bar *
append team-foo prob-a
1402 Accepted.
.
rem Hmm...
delete team-bar *
show * *
done
```
Sample 1 output:
```
team-foo
prob-a
1305 Wrong answer.
.
team-foo
prob-b
NO DATA
.
team-bar
prob-a
NO DATA
.
team-bar
prob-b
1400 Accepted.
.
*
team-foo
prob-a
1305 Wrong answer.
1402 Accepted.
.
*
```

## Constraints

The input file is at most 100000 lines long; each line is at most 1000 characters long; a record-list or field-list contains at most 10 names.

## Notes

The sample pins down several behaviours the text leaves vague, and the archived program follows the sample: a show emits one block per (record, field) pair — record name, field name, contents (or NO DATA), then a "." line; '*' for fields means every field present anywhere in the database (team-foo is shown with prob-b, which only team-bar has, answered NO DATA); when the record-list is '*', the blocks are framed by a "*" line before and after. The sample's "rem Hmm..." line has only one list and names a record that does not exist, so it is a no-op (the program accepts a missing field-list as '*'). The statement gives rem and delete-with-fields the same description; the program implements both as removing the fields (a record left with no fields is removed), with delete's '*' field-list removing whole records.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
