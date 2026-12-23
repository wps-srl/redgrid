<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

/**
 * @file
 * @brief Updates the address of the gateways: php check_ip.php
 *
 * Needs vpn_lookup_url in store/config.ini: a web service that, called with a VPN name
 * added at the end, answers with its address. A gateway without a VPN name is asked for
 * to the one it is connected to. The address -1 means that the gateway is not reachable,
 * and node_controller uses it to raise the offline alarm.
 */

require_once __DIR__ . "/../server/db_connection.php";

$lookup = redgrid_config("vpn_lookup_url");
if ($lookup === "")
	exit("vpn_lookup_url is missing in store/config.ini\n");

function fetch_address($url)
{
	$context = stream_context_create(array("http" => array("timeout" => 10)));
	$address = trim((string) @file_get_contents($url, false, $context));
	return filter_var($address, FILTER_VALIDATE_IP) ? $address : "";
}

$nodes = mysqli_query($conn, "select n.node_id, n.vpn_name, g.vpn_name as parent_vpn from nodes n
	join node_tree t on t.child_code=n.node_id left join nodes g on g.node_id=t.parent_code where n.kind<>'server'");

while ($node = mysqli_fetch_assoc($nodes)) {
	$address = "";
	if ((string) $node["vpn_name"] !== "")
		$address = fetch_address($lookup . urlencode($node["vpn_name"]));
	else if ((string) $node["parent_vpn"] !== "") {
		$parent = fetch_address($lookup . urlencode($node["parent_vpn"]));
		if ($parent !== "")
			$address = fetch_address("http://" . $parent . "/check_node_ip.php?id=" . urlencode($node["node_id"]));
	}
	mysqli_query($conn, "update nodes set ip_address='" . db_escape($address === "" ? "-1" : $address)
		. "' where node_id='" . db_escape($node["node_id"]) . "'");
}
?>
