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
			$data=$_GET["from"]." ".$_GET["fromTime"];

			// second date of the range
			$data2=$_GET["to"]." ".$_GET["toTime"];
			
			$queryDataTo=$data;
			$queryDataFrom=$data;
		
			date_default_timezone_set("Europe/Rome");			
					
			$strtDt  = strtotime($data);
			
			$now = date("Y-m-d H:i:s");
			if(strtotime($data2)>strtotime($now))
				$endDt  = strtotime($now);
			else
				$endDt  = strtotime($data2);
			$queryDt=$strtDt;
			$resultString="";
			$i=1;

			while ($queryDt<$endDt){
			
							
				$dateTime = strtotime('+15 minutes', strtotime($queryDataFrom));			
				$queryDataTo = date("Y-m-d H:i:s",$dateTime);
				$queryDt=$dateTime;
				$query1="select (avg(measurement)) as med from signals where node_code='".db_escape($id)."' and port='".db_escape($port)."' and inserted_at <= '".db_escape($queryDataTo)."' and inserted_at >= '".db_escape($queryDataFrom)."' order by inserted_at asc;";
				$queryDataFrom=$queryDataTo;
				$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
				$rowData1=mysqli_fetch_array($ris1);
				$med=$rowData1['med'];				
				$resultString.=$med.'#'.$queryDataTo.":00#".$i.";";
				$i=$i+1;
				
			
			}
			
			echo $resultString;
				
		
?>