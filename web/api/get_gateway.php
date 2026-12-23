 <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";

				//////////////////////////////////////////////
				// Returns the list of gateways in the network 
				///////////////////////////////////////////////
				
				$query1="SELECT node_id,kind FROM nodes where kind='aggregator'";
				$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
				$rowData1=mysqli_fetch_array($ris1);
				$idList= $rowData1['node_id'];
				while($rowData1=mysqli_fetch_array($ris1))
				{
					$id=$rowData1['node_id'];
					
					$idList.=',';					
					$idList.= $rowData1['node_id'];
					
									
				}
				echo $idList;					
					
		
			
	?>