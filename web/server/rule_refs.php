<?php
/*
 * SPDX-FileCopyrightText: 2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Finds which readings a rule is about, for rules.ref_node and rules.ref_ports.
 */

/**
 * Reads the conditions of a rule, in one of the two forms used by the interface:
 * "*c_NODE-PORT:gt:30&NODE-PORT:lt:5*a_..." or "NODE|PORT|gt|30;NODE|PORT|lt|5;".
 *
 * Returns the node and its ports separated by commas. Without $node the first one is used.
 */
function rule_references($conditions, $node = "")
{
	$readings = array();
	if (strpos($conditions, "|") !== false) {
		foreach (explode(";", $conditions) as $condition)
			$readings[] = array_slice(explode("|", $condition), 0, 2);
	} else {
		foreach (explode("*", $conditions) as $part)
			if (strncmp($part, "c_", 2) === 0)
				foreach (explode("&", substr($part, 2)) as $condition)
					$readings[] = explode("-", explode(":", $condition)[0], 2);
	}

	$ports = array();
	foreach ($readings as $reading) {
		if (count($reading) != 2 || $reading[0] === "" || $reading[1] === "")
			continue;
		if ($node === "")
			$node = $reading[0];
		if ($reading[0] === $node)
			$ports[$reading[1]] = true;
	}
	return array($node, implode(",", array_keys($ports)));
}
?>
