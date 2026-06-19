CREATE DATABASE iot;
USE iot;

CREATE TABLE sensor_data (
  id INT AUTO_INCREMENT PRIMARY KEY,
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  temperature FLOAT,
  humidity FLOAT,
  pressure FLOAT,
  noise FLOAT
);

SELECT * FROM sensor_data ORDER BY id DESC;
