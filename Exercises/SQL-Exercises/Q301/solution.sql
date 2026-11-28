-- 1
SELECT locker_number FROM locker WHERE location = 'East Wing';

-- 2
SELECT name, class FROM student WHERE class LIKE '5%';

-- 3
SELECT student.name, locker.location FROM student JOIN locker ON locker.occupant_id = student.student_id;

-- 4
SELECT student.name FROM student JOIN locker ON locker.occupant_id = student.student_id WHERE locker.locker_number = 1138;
