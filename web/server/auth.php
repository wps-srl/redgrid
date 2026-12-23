<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Access control, included by every page.
 *
 * A page is served to users who logged in. The read only API (api/get_*) can also be
 * used by programs that send the header "X-Api-Key" with the value of api_key in
 * store/config.ini. Pages that must be open to everyone define REDGRID_PUBLIC first.
 */

/** Reads a value from store/config.ini, "" when it is missing. */
function redgrid_config($key)
{
	static $config = null;
	if ($config === null) {
		$config = array();
		foreach (@file(__DIR__ . "/../store/config.ini") ?: array() as $line) {
			$parts = explode(":", $line, 2);
			if (count($parts) == 2)
				$config[trim($parts[0])] = trim($parts[1]);
		}
	}
	return isset($config[$key]) ? $config[$key] : "";
}

/** Makes a text safe to be shown in a page. */
function html($text)
{
	return htmlspecialchars((string) $text, ENT_QUOTES, "UTF-8");
}

function is_administrator()
{
	return PHP_SAPI === "cli" || (isset($_SESSION['userType']) && $_SESSION['userType'] === "administrator");
}

/** Stops the request if the user is not an administrator. */
function require_administrator()
{
	if (!is_administrator()) {
		http_response_code(403);
		exit("Only an administrator can do this");
	}
}

if (PHP_SAPI !== "cli") {
	ini_set("display_errors", "0");
	header("X-Content-Type-Options: nosniff");
	header("X-Frame-Options: SAMEORIGIN");

	if (session_status() !== PHP_SESSION_ACTIVE) {
		session_name("redgrid");
		session_set_cookie_params(array(
			"path" => "/",
			"httponly" => true,
			"secure" => !empty($_SERVER['HTTPS']) && $_SERVER['HTTPS'] !== "off",
			// the browser never sends the cookie with requests started by other sites
			"samesite" => "Strict"));
		ini_set("session.use_strict_mode", "1");
		session_start();
	}

	$redgridScript = basename($_SERVER['SCRIPT_NAME']);
	$redgridFolder = basename(dirname($_SERVER['SCRIPT_NAME']));

	// the API answers with plain text: a browser must not read it as a page
	if ($redgridFolder === "api")
		header("Content-Type: text/plain; charset=utf-8");

	if (!defined("REDGRID_PUBLIC") && !isset($_SESSION['nickname'])) {
		$key = redgrid_config("api_key");
		$sent = isset($_SERVER['HTTP_X_API_KEY']) ? $_SERVER['HTTP_X_API_KEY'] : "";
		$readOnlyApi = $redgridFolder === "api" && strncmp($redgridScript, "get_", 4) === 0;

		if (!($readOnlyApi && $key !== "" && hash_equals($key, $sent))) {
			if ($redgridFolder === "api" || $redgridFolder === "server") {
				http_response_code(401);
				exit("Login required");
			}
			header("Location: login.html");
			exit;
		}
	}
}
?>
