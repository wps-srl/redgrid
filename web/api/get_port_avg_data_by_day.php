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
			$data=$_GET["from"]." 00:00:00";

			// second date of the range
			$data2=$_GET["to"]." 23:59:59";


			$resultString="";
			//$query1="select * from signals order by inserted_at desc limit 1;
			$query1="select (avg(measurement)) as med, DATE_FORMAT(inserted_at,'%d/%m') as d from signals where node_code='".db_escape($id)."' and port='".db_escape($port)."' and inserted_at <= '".db_escape($data2)."' and inserted_at >= '".db_escape($data)."' group by DATE_FORMAT(inserted_at,'%d/%m') order by inserted_at asc;";
			
			$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

				$i=1;
				while($rowData1=mysqli_fetch_array($ris1))
				{					
					$med=$rowData1['med'];
					$h=$rowData1['d'];				
					$resultString.=$med.'#'.$h."#".$i.";";
					$i=$i+1;
				}
				echo $resultString; 
			
?>