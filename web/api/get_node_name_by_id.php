<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
				require_once __DIR__ . "/../server/db_connection.php";

				  /////////////////////////////////////////////////////
				 // returns the list of nodes with their types //
				/////////////////////////////////////////////////////
				$id=$_GET["id"];

				$query1="SELECT name FROM nodes where node_id='".db_escape($id)."'";
				$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
				$num=mysqli_num_rows($ris1);
				
				$resultString="";
				
				if($num!=0)
				{
					
					$rowData1=mysqli_fetch_array($ris1);
					$nodeId=$rowData1['node_id'];
					$name=$rowData1['name'];
					
					$resultString.=$name;

					while($rowData1=mysqli_fetch_array($ris1))
					{
						
						$nodeId=$rowData1['node_id'];
						$name=$rowData1['name'];
					
						$resultString.=";".$nodeId."#".$name;

					}
				}
				
			    echo $resultString;
	

?>