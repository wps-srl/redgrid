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
			$from=$_GET["dat"];

			// second date of the range
			$to=$_GET["dat2"];

			// first date of the range
			$start=$_GET["start"];

			// second date of the range
			$end=$_GET["end"];


			// second date of the range
			$day=$_GET["day"];

			// second date of the range
			$type=$_GET["type"];

			$resultString="";
			
			  $query1="select  max(measurement) as maximum, min(measurement) as minimum, DATE_FORMAT(inserted_at,'%d/%m/%y %H:%i') as inserted_at
                         from signals
                         where node_code='".db_escape($id)."' and port='".db_escape($port)."' and inserted_at>= '".db_escape($from)." 00:00:00'
                         and inserted_at<= '".db_escape($to)."  23:59:59'
                         and DATE_FORMAT(inserted_at,'%H:%i') < '".db_escape($end)."'
                         and DATE_FORMAT(inserted_at,'%H:%i') > '".db_escape($start)."'
                         and DATE_FORMAT(inserted_at,'%w') in (".db_number($day).")";


			
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$max=$rowData1['maximum'];
				$min=$rowData1['minimum'];
				
					
				$resultString.=$max.'#'.$min;
				
				// handle the other rows of the result

				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$max=$rowData1['maximum'];
					$min=$rowData1['minimum'];
								
					$resultString.=$max.'#'.$min;


				}
				
			
			}
			
			
			echo $resultString;
			    //12#2015-07-17 12:06:00#1;34#2015-07-17 09:00:00#1;112#2015-07-17 10:53:02#1	
			//echo "12#2015-07-17 12:06:00#1;34#2015-07-17 09:00:00#1;112#2015-07-17 10:53:02#1";
?>