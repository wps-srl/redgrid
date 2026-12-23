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


				$query1="SELECT latitude,longitude FROM nodes where node_id='".db_escape($_GET["id"])."'";
				$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
				$num=mysqli_num_rows($ris1);
				
				$resultString="";
				
				if($num!=0)
				{
					
					$rowData1=mysqli_fetch_array($ris1);
					$latitude=$rowData1['latitude'];
					$longitude=$rowData1['longitude'];
					
					$resultString.=$latitude."#".$longitude ;
				}
				
			    echo $resultString;
	

?>