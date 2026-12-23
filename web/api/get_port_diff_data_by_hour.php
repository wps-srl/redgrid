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
			//$query1="select (max(measurement)-min(measurement)) as sub, DATE_FORMAT(inserted_at,'%H') as h from signals where node_code='".$id."' and port='".$port."' and inserted_at <= '".$data2."' and inserted_at >= '".$data."' group by DATE_FORMAT(inserted_at,'%H');";
			$query1="select (max(measurement)) as sub, min(measurement) as m, DATE_FORMAT(inserted_at,'%d/%m %H') as h from signals where node_code='".db_escape($id)."' and port='".db_escape($port)."' and inserted_at <= '".db_escape($data2)."' and inserted_at >= '".db_escape($data)."' group by DATE_FORMAT(inserted_at,'%d/%m %H');";
			

			//$query1="SELECT max(measurement) as maximum, min(measurement) as minimum FROM signals WHERE port='".$port."' and node_code='".$id."' and inserted_at <= '".$data2."' and inserted_at >= '".$data."'";
			
			$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				//$rowData1=mysqli_fetch_array($ris1);
					
				$i=1;
				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					if($i==1)
						$predMax=$rowData1['m'];
										
					$sub=$rowData1['sub']-$predMax;
					$h=$rowData1['h'];
								
					$resultString.=$sub.'#'.$h.":00#".$i.";";
					$predMax=$rowData1['sub'];				
					$i=$i+1;

				}
				
				
			
			}
			
			echo $resultString;			
			
			
?>