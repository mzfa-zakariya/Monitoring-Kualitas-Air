-- Tabel penyimpanan data Monitoring Kualitas Air
-- Impor file ini lewat phpMyAdmin setelah membuat database.

CREATE TABLE IF NOT EXISTS sensor_data (
  id INT AUTO_INCREMENT PRIMARY KEY,
  tds FLOAT NOT NULL,
  ph FLOAT NOT NULL
);
