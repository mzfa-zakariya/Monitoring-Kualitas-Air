<?php
include 'koneksi.php';

header('Content-Type: application/json');

if ($_SERVER["REQUEST_METHOD"] == "POST") {
    // Menerima data dari ESP
    $tds = trim($_POST['tds'] ?? '');
    $ph = trim($_POST['ph'] ?? '');

    // Hanya angka yang boleh disimpan
    if (!is_numeric($tds) || !is_numeric($ph)) {
        http_response_code(400);
        echo json_encode(["status" => "error", "message" => "Data tds dan ph harus berupa angka"]);
        exit;
    }

    // Prepared statement untuk mencegah SQL injection
    $tds = (float) $tds;
    $ph = (float) $ph;
    $stmt = mysqli_prepare($conn, "INSERT INTO sensor_data (tds, ph) VALUES (?, ?)");
    mysqli_stmt_bind_param($stmt, "dd", $tds, $ph);

    if (mysqli_stmt_execute($stmt)) {
        echo json_encode(["status" => "success", "message" => "Data berhasil disimpan"]);
    } else {
        http_response_code(500);
        echo json_encode(["status" => "error", "message" => "Data gagal disimpan"]);
    }
} else {
    // Menampilkan data terbaru
    $query = "SELECT tds, ph FROM sensor_data ORDER BY id DESC LIMIT 1";
    $result = mysqli_query($conn, $query);
    $data = mysqli_fetch_assoc($result);

    echo json_encode($data);
}
?>
