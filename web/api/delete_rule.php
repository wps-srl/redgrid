<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";
	require_administrator();
			include("../server/query_rules.php");

			////////////////////////////////////////////////////////
			// deletes the command whose id is received as parameter //
			////////////////////////////////////////////////////////
			
			$id=$_GET["id"];
			//$id=58;
			
			
			// edits a command
			deleteCommand($id);
?>						
