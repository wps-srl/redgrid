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
		

			$resultString="";
			
			$query1="SELECT status FROM nodes WHERE node_id='".db_escape($id)."'";
		
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{
				$rowData1=mysqli_fetch_array($ris1);
				$resultString=$rowData1['status'];
			}
			
			
			
			
			echo $resultString;
			    //12#2015-07-17 12:06:00#1;34#2015-07-17 09:00:00#1;112#2015-07-17 10:53:02#1	
			//echo "12#2015-07-17 12:06:00#1;34#2015-07-17 09:00:00#1;112#2015-07-17 10:53:02#1";
?>