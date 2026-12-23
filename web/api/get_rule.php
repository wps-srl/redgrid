<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";
			
			/////////////////////////////////////////////////////////////////////////////////////////////////////
			// returns all the rules in the database in the format:
			// rule id#rule name#rule string in formal format#rule string in user format 
			// #alarm string#alarm cleared string ; next command 
			/////////////////////////////////////////////////////////////////////////////////////////////////////
			
			

			$resultString="";
			
			$query1="SELECT id,name,string,userString,alarm,alarmCleared,sec,out_sec,id_dest FROM rules";
			
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$id=$rowData1['id'];
				$name=$rowData1['name'];
				$string=$rowData1['string'];
				$userString=$rowData1['userString'];
				$alarm=$rowData1['alarm'];
				$alarmCleared=$rowData1['alarmCleared'];
				$hold=$rowData1['sec'];
				$holdActuation=$rowData1['out_sec'];
				$id_dest=$rowData1['id_dest'];
				
				
				
				$resultString.=$id.'#'.$name.'#'.$string.'#'.$userString.'#'.$alarm.'#'.$alarmCleared.'#'.$hold.'#'.$holdActuation.'#'.$id_dest;
				
				
				// handle the other rows of the result
				
				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$id=$rowData1['id'];
					$name=$rowData1['name'];
					$string=$rowData1['string'];
					$userString=$rowData1['userString'];
					$alarm=$rowData1['alarm'];
					$alarmCleared=$rowData1['alarmCleared'];
					$hold=$rowData1['sec'];
				    $holdActuation=$rowData1['out_sec'];
					$id_dest=$rowData1['id_dest'];
					
					$resultString.=';'.$id.'#'.$name.'#'.$string.'#'.$userString.'#'.$alarm.'#'.$alarmCleared.'#'.$hold.'#'.$holdActuation.'#'.$id_dest;

				}
				
			}
			
			
			echo $resultString;
			
	
	?>						