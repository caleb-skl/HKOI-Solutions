-- 1
SELECT * FROM computer WHERE cores >= 8;

-- 2
SELECT * FROM computer WHERE ssd_gb <> hdd_gb;

-- 3
SELECT model, cpu_name, ram_gb, cores FROM computer WHERE ram_gb < 4 * cores;

-- 4
SELECT model, ssd_gb + hdd_gb AS total_storage FROM computer WHERE model = 'BananaBook Pro 14';
