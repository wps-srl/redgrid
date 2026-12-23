<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

require_once __DIR__ . "/db_connection.php";

$password = isset($_POST['password']) ? (string) $_POST['password'] : "";
$current = isset($_POST['currentPassword']) ? (string) $_POST['currentPassword'] : "";
$email = !empty($_POST['Email']) ? (string) $_POST['Email'] : $_SESSION['email'];
$name = db_escape($_SESSION['nickname']);

$user = mysqli_fetch_assoc(mysqli_query($conn, "SELECT password FROM users WHERE name='" . $name . "'"));

if (!$user || !password_verify($current, $user['password']))
	$message = "The current password is wrong";
else if (!filter_var($email, FILTER_VALIDATE_EMAIL))
	$message = "The e-mail address is not valid";
else if ($password !== "" && strlen($password) < 8)
	$message = "The new password must have at least 8 characters";
else {
	$sql = "UPDATE users SET email='" . db_escape($email) . "'";
	if ($password !== "")
		$sql .= ", password='" . db_escape(password_hash($password, PASSWORD_DEFAULT)) . "'";
	mysqli_query($conn, $sql . " WHERE name='" . $name . "'");
	$_SESSION['email'] = $email;
	$message = "Data successfully edited";
}
?>
<script>
	alert("<?php echo $message; ?>");
	window.location.href = "../profile.php";
</script>
