<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

	require_once __DIR__ . "/../server/db_connection.php";
	require_administrator();

	$id=(int) $_GET["id"];


		$query="select ref_node from rules where id=".db_number($id);
		$result = mysqli_query($conn,$query)or die ('query1 failed');
		$rowData1=mysqli_fetch_array($result);

		$query="delete from rules where id=".db_number($id);
		
		if ($rowData1)
			file_put_contents("../store/rules/DELETE_".basename($rowData1[0])."_".$id.".ini","delete\n");

		$result = mysqli_query($conn,$query)or die ('query1 failed');
		echo 'ok';


	   

?>