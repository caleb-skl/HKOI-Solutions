-- 1
SELECT username FROM actions EXCEPT SELECT username FROM actions WHERE action_type = 'Create Thread';

-- 2
SELECT username FROM actions WHERE action_type = 'Create Thread' EXCEPT SELECT username FROM actions WHERE action_type = 'Post Reply';

-- 3
SELECT username FROM actions WHERE action_type = 'Post Reply' EXCEPT SELECT username FROM actions WHERE action_type = 'Create Thread';

-- 4
SELECT username FROM actions WHERE action_type = 'Post Reply' EXCEPT SELECT username FROM actions WHERE action_type = 'Create Thread' EXCEPT SELECT username FROM actions WHERE action_type = 'Like Post';
