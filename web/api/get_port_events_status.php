<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
require_once __DIR__ . "/../server/db_connection.php";
		
			/////////////////////////////////////////////////////////////////////////////
			//returns the data sent by a node in the given time range
			/////////////////////////////////////////////////////////////////////////////
			

			// id of the requested node
			//$id=$_GET["idPort"];
			
			$port=$_GET["port"];
			$node=$_GET["node"];			

			$resultString="";
			
			//$query1="select state from rules a join events e on a.id=e.id_rule where ref_ports in (select port_name from probe where probe_id=".$id.") order by inserted_at desc limit 0,1;";
			$query1="select state from rules a join events e on a.id=e.id_rule where ref_ports in (select port_name from probe where node_code='".db_escape($node)."' and port_name='".db_escape($port)."') order by inserted_at desc limit 0,1;";
			//echo $query1;
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				echo $rowData1['state'];
				
				
			
			}else echo 0;
			
			
			
?>