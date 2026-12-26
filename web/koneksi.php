<?php
$host = "localhost";
$user = "USER_DATABASE";
$pass = "PASSWORD_DATABASE";
$db = "NAMA_DATABASE";

$conn = mysqli_connect($host, $user, $pass, $db);

if (!$conn) {
    die("Koneksi gagal: " . mysqli_connect_error());
}
?>
