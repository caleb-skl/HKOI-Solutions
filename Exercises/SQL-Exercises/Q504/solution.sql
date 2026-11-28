-- 1
SELECT course_name FROM course WHERE department = 'Computer Science';

-- 2
SELECT name FROM student WHERE major = 'Data Science' ORDER BY name ASC;

-- 3
SELECT AVG(grade) AS average_grade FROM enrollment WHERE course_id = 'CS101' AND semester = 'Fall 2023';

-- 4
SELECT course.course_name FROM enrollment JOIN course ON course.course_id = enrollment.course_id WHERE enrollment.semester = 'Fall 2023' GROUP BY enrollment.course_id, course.course_name HAVING COUNT(*) >= 4;

-- 5
SELECT DISTINCT student.name FROM student JOIN enrollment ON enrollment.student_id = student.student_id JOIN course ON course.course_id = enrollment.course_id WHERE course.department = 'Computer Science' AND student.major <> 'Computer Science';
