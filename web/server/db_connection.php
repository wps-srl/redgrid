<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Database connection. Including this file also requires a logged in user.
 */

require_once __DIR__ . "/auth.php";

// global on purpose: this file can be included from inside a function
$GLOBALS['conn'] = mysqli_connect(
	redgrid_config("host"), redgrid_config("user"), redgrid_config("password"), redgrid_config("namedb"));
mysqli_set_charset($GLOBALS['conn'], "utf8mb4");
// several queries rely on '' becoming 0 or the next identifier, which strict mode refuses
mysqli_query($GLOBALS['conn'], "SET SESSION sql_mode='NO_ENGINE_SUBSTITUTION'");

/** Escapes a value placed between quotes in an SQL query. */
function db_escape($value)
{
	return mysqli_real_escape_string($GLOBALS['conn'], (string) $value);
}

/** Returns a value that can be used without quotes in an SQL query: always a number. */
function db_number($value)
{
	return is_numeric($value) ? $value + 0 : 0;
}
/** Returns one number of a date already split, or the whole value when it is not a list. */
function date_part($values, $index = 0)
{
	$value = is_array($values) ? (isset($values[$index]) ? $values[$index] : 0) : $values;
	return (int) $value;
}

/** Cuts a text already made safe by fetch_html, without breaking letters or entities. */
function shorten($safe, $length)
{
	$text = html_entity_decode($safe, ENT_QUOTES, "UTF-8");
	return mb_strlen($text) > $length ? html(mb_substr($text, 0, $length)) . " [...]" : $safe;
}

/**
 * Reads the next row of a result to be shown in a page: every text is made safe, because
 * names and messages come from the gateways and from the users.
 * "userString" describes a rule and keeps its simple formatting; "string" is the coded
 * form of a rule, which is only parsed.
 */
function fetch_html($result)
{
	$row = mysqli_fetch_array($result);
	if (!$row)
		return $row;
	$fields = mysqli_fetch_fields($result);
	foreach ($fields as $i => $field) {
		if ($row[$i] === null || $field->name === "string")
			continue;
		// the labels of the operators are numeric entities, as &#60, and are kept
		$safe = preg_replace('/&amp;(#[0-9]{2,5}\b)/', '&$1', html($row[$i]));
		if ($field->name === "userString")
			$safe = preg_replace('#&lt;(/?(?:b|i|br|h3|h4)) ?/?&gt;#i', '<$1>', $safe);
		$row[$i] = $row[$field->name] = $safe;
	}
	return $row;
}
?>
