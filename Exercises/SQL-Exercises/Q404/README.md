# Q404 — Subqueries: Playlist analysis

Source: https://judge.hkoi.org/task/Q404 · Checker: column names: any; column order: must match; row order: any

## Problem

Write 4 SQL statements:

1. Find the songs that appear in any playlist with more than 5 songs. The result should include the song title.
2. Find the songs that appear in all playlists with at most 5 songs. The result should include the song title.
3. Find the average number of songs per playlist. The result should include the average number of songs.
4. Find the total number of songs in all 'mini' playlists (playlists with 5 or fewer songs). If there are no mini playlists, the result should be NULL. The result should include the total number of songs.

## Schema

Table `playlists` (primary key `playlist_id`): playlist_id (Integer), playlist_name (Character).

Table `playlist_songs` (no primary key shown): playlist_id (Integer), song_id (Integer), song_title (Character).

## Sample data

```
playlists (playlist_id, playlist_name):
1, Chill Vibes
2, Workout Mix
3, Study Focus

playlist_songs (playlist_id, song_id, song_title):
1, 1, Blinding Lights
1, 2, Watermelon Sugar
1, 3, Shape of You
2, 1, Blinding Lights
2, 2, Watermelon Sugar
2, 3, Shape of You
2, 4, Bohemian Rhapsody
2, 5, Rolling in the Deep
2, 6, Imagine
3, 7, Weightless
3, 2, Watermelon Sugar
```

## Expected result (on the sample data)

Statement 1 (song_title): Blinding Lights; Bohemian Rhapsody; Imagine; Rolling in the Deep; Shape of You; Watermelon Sugar.

Statement 2 (song_title): Watermelon Sugar.

Statement 3 (avg_songs): 3.6666666666666665 (11 songs / 3 playlists).

Statement 4 (num_songs): 5 (mini playlists 1 and 3 hold 3 + 2 songs).

## Notes

For Statement 4, if there are no mini playlists the inner query produces no rows and SUM over the empty set is NULL, as required.

## Answer

See [`solution.sql`](./solution.sql) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
