<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

require_once __DIR__ . "/db_connection.php";


if(isset($_GET["fun"]))
			{

				$function=$_GET["fun"];
				switch($function)
				{
					case 1:
							
							ajax_map();
							
					break;
											
				}

			}

/** Sends the position and the name of the nodes that have coordinates, as JSON. */
function ajax_map()
{
	global $conn;
	$nodes = array();
	$result = mysqli_query($conn, "SELECT latitude, longitude, name FROM nodes WHERE latitude IS NOT NULL AND longitude IS NOT NULL");

	while ($row = mysqli_fetch_assoc($result))
		$nodes[] = array("lat" => (float) $row["latitude"], "lng" => (float) $row["longitude"], "name" => $row["name"]);

	header("Content-Type: application/json");
	echo json_encode($nodes);
}
?>
