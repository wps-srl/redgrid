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
			$id=$_GET["id"];
			
			// port_name  richieto
			$port=$_GET["port"];


			$resultString="";
			//$query1="select * from signals order by inserted_at desc limit 1;
			//$query1="SELECT max(measurement)as maximum, inserted_at FROM signals WHERE port='".$port."' and node_code='".$id."'";
			$query1="SELECT  inserted_at, measurement as minimum FROM signals WHERE port='".db_escape($port)."' and node_code='".db_escape($id)."' and measurement=(select min(measurement) from signals where  port='".db_escape($port)."' and node_code='".db_escape($id)."')";
			//echo $query1;
			$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$date = date_create($rowData1['inserted_at']);

				$time2 = date_format($date, 'd-m-Y H:i:s');
				echo $rowData1['minimum']."#".$time2 ;




				
			
			}else 		
			
				echo 0;
			
?>