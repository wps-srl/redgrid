    <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";
	
	///////////////////////////////////////////////////////////
	//returns the data of the node with the given ID
	///////////////////////////////////////////////////////////
	
	$id = $_GET['id'];
	
	// test id
	//$id='aaa';


				$query1="SELECT* FROM nodes WHERE node_id='".db_escape($id)."'";
				$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
				while($rowData1=mysqli_fetch_array($ris1))
				{
					$id=$rowData1['node_id'];
					$name=$rowData1['name'];											
					$is_new=$rowData1['is_new'];
					$latitude=$rowData1['latitude'];
					$longitude=$rowData1['longitude'];
					$address=$rowData1['ip_address'];
					$frequency=$rowData1['optimal_frequency'];
					$kind=$rowData1['kind'];
					
					$info= array($id,$name,$is_new,$latitude,$longitude,$address,$frequency,$kind);
				
					echo $info[0],',',$info[1],',',$info[2],',',$info[3],',',$info[4],',',$info[5],',',$info[6],',',$info[7];

				}
									
					
		
			
	?>						