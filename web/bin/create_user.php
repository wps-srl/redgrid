<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Creates a user, or changes the password of an existing one.
 *
 * usage: php create_user.php name e-mail administrator|standard
 * The password is read from the standard input.
 */

require_once __DIR__ . "/../server/db_connection.php";

if ($argc != 4 || !in_array($argv[3], array("administrator", "standard"), true))
	exit("usage: php create_user.php name e-mail administrator|standard\n");

fwrite(STDERR, "Password (at least 8 characters): ");
$tty = stream_isatty(STDIN);
if ($tty)
	shell_exec("stty -echo");
$password = rtrim((string) fgets(STDIN), "\r\n");
if ($tty)
	shell_exec("stty echo");
fwrite(STDERR, "\n");

if (strlen($password) < 8) {
	fwrite(STDERR, "The password is too short\n");
	exit(1);
}

$name = db_escape($argv[1]);
$hash = db_escape(password_hash($password, PASSWORD_DEFAULT));
$found = mysqli_num_rows(mysqli_query($conn, "SELECT user_id FROM users WHERE name='" . $name . "'"));

if ($found)
	mysqli_query($conn, "UPDATE users SET password='" . $hash . "', email='" . db_escape($argv[2]) . "', kind='" . db_escape($argv[3]) . "', verified='1' WHERE name='" . $name . "'");
else
	mysqli_query($conn, "INSERT INTO users (name,password,kind,email,key_control,verified) VALUES ('" . $name . "','" . $hash . "','" . db_escape($argv[3]) . "','" . db_escape($argv[2]) . "','','1')");

echo $found ? "User updated\n" : "User created\n";
?>
