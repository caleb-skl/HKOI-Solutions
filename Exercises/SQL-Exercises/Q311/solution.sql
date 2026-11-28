-- 1
SELECT movie.title FROM movie, director WHERE movie.director_id = director.director_id AND director.name = 'Christopher Nolan';

-- 2
SELECT movie.title, director.name FROM movie NATURAL JOIN director;

-- 3
SELECT director.name, SUM(movie.box_office_revenue) AS box_revenue FROM director JOIN movie ON movie.director_id = director.director_id GROUP BY director.director_id, director.name;

-- 4
SELECT actor.name FROM actor JOIN movie_actor ON movie_actor.actor_id = actor.actor_id JOIN movie ON movie.movie_id = movie_actor.movie_id WHERE movie.title = 'Inception';

-- 5
SELECT director.name, COUNT(movie.movie_id) AS num_movies FROM director JOIN movie ON movie.director_id = director.director_id GROUP BY director.director_id, director.name HAVING COUNT(movie.movie_id) > 1;
