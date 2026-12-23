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
			$module=$_GET['module'];
			$id_dest=$_GET['id_dest'];

			
			$query1="SELECT * FROM rules where module='".db_escape($module)."' and id_dest='".db_escape($id_dest)."'";
			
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
				$ref_node=$rowData1['ref_node'];
				$actionString=$rowData1['actionString'];
				$conditionString=$rowData1['conditionString'];
				$dateVal=$rowData1['dateVal'];
				$timeVal=$rowData1['timeVal'];
				$dayVal=$rowData1['dayVal'];
				$type=$rowData1['type'];
				$s=$rowData1['sync'];
				
				
				
				$resultString.=$id.'#'.$name.'#'.$string.'#'.$userString.'#'.$alarm.'#'.$alarmCleared.'#'.$hold.'#'.$holdActuation.'#'.$id_dest.'#'.$ref_node.'#'.$actionString.'#'.$conditionString.'#'.$dateVal.'#'.$timeVal.'#'.$dayVal."#".$type."#".$s."/";
				
				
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
				$ref_node=$rowData1['ref_node'];
				$actionString=$rowData1['actionString'];
				$conditionString=$rowData1['conditionString'];
				$dateVal=$rowData1['dateVal'];
				$timeVal=$rowData1['timeVal'];
				$dayVal=$rowData1['dayVal'];
				$type=$rowData1['type'];
				$s=$rowData1['sync'];

					
					$resultString.=$id.'#'.$name.'#'.$string.'#'.$userString.'#'.$alarm.'#'.$alarmCleared.'#'.$hold.'#'.$holdActuation.'#'.$id_dest.'#'.$ref_node.'#'.$actionString.'#'.$conditionString.'#'.$dateVal.'#'.$timeVal.'#'.$dayVal."#".$type."#".$s."/";
				}
				
			}
			
			
			echo $resultString;
			
	
	?>						