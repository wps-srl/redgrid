    <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";
			
			/////////////////////////////////////////////////////////////////////////////////////////////////////
			// returns the server id
			/////////////////////////////////////////////////////////////////////////////////////////////////////
			
			

			$resultString="";
			
			$query1="SELECT node_id FROM nodes where kind='server'";
			
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				
				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$id=$rowData1['node_id'];
				$resultString=$id;
			}
			
			
			echo trim($resultString);
			
	
	?>