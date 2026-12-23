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


			// first date of the range
			$data=$_GET["from"];
			
			// first date of the range
			$fromTime=$_GET["fromTime"];

			// second date of the range
			$data2=$_GET["to"];
		
			// second date of the range
			$toTime=$_GET["toTime"];
			

			$resultString="";
			
			$query1="SELECT node_code,measurement,inserted_at,port FROM signals WHERE port='".db_escape($port)."' and node_code='".db_escape($id)."' and inserted_at <= '".db_escape($data2)." ".db_escape($toTime)."' and inserted_at > '".db_escape($data)." ".db_escape($fromTime)."' order by inserted_at desc";
			
			
			
			//echo $query1;
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$measurement=$rowData1['measurement'];
				$inserted_at=$rowData1['inserted_at'];
				$port_name=$rowData1['port'];
					
				$resultString.=$measurement.'#'.$inserted_at.'#'.$port_name;
				
				// handle the other rows of the result

				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$measurement=$rowData1['measurement'];
					$inserted_at=$rowData1['inserted_at'];
					$port_name=$rowData1['port'];
					
					$resultString.=';'.$measurement.'#'.$inserted_at.'#'.$port_name;

				}
				
			
			}
			
			
			echo $resultString;
			    //12#2015-07-17 12:06:00#1;34#2015-07-17 09:00:00#1;112#2015-07-17 10:53:02#1	
			//echo "12#2015-07-17 12:06:00#1;34#2015-07-17 09:00:00#1;112#2015-07-17 10:53:02#1";
?>