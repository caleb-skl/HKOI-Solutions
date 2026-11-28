-- 1
SELECT pid FROM pokemon WHERE pname = 'Pikachu';

-- 2
SELECT ptype.tname AS type FROM ptype JOIN pokemon ON pokemon.pid = ptype.pid WHERE pokemon.pname = 'Charmander';

-- 3
SELECT pokemon.pname FROM pokemon JOIN ptype ON ptype.pid = pokemon.pid WHERE ptype.tname = 'Normal';

-- 4
SELECT pname FROM pokemon WHERE pid IN (SELECT pid FROM ptype WHERE tname = 'Grass') AND pid IN (SELECT pid FROM ptype WHERE tname = 'Poison');
