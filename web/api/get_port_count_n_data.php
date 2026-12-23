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

			//number of rows
			$n = $_GET["n"];
			

			$resultString="";
			

			$query1="select count(measurement) as number, measurement from signals where node_code='".db_escape($id)."' and port='".db_escape($port)."' group by measurement limit 0,".db_number($n);
			
			//echo $query1;
			//$query1="SELECT max(measurement) as maximum, min(measurement) as minimum FROM signals WHERE port='".$port."' and node_code='".$id."' and inserted_at <= '".$data2."' and inserted_at > '".$data."'";
			
			$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				//$rowData1=mysqli_fetch_array($ris1);
					
				$i=1;
				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$number=$rowData1['number'];
					$d=$rowData1['measurement'];
								
					$resultString.=$number.'#'.$d.";";
					$i=$i+1;


				}
				
				
			
			}
			
			echo $resultString;			
			
			
?>