   <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
				require_once __DIR__ . "/../server/db_connection.php";

				//////////////////////////////////////////////////////////////////////////////////
				// returns the list of nodes in the network with their probes, in json format  //
				//////////////////////////////////////////////////////////////////////////////////


				$query1="select n.*, p.parent_code, v.* from nodes n join node_tree p on n.node_id = p.child_code join video_ports v on n.node_id = v.node where kind='nodeVideo'";
				$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
				$num=mysqli_num_rows($ris1);
				
				$nodes =array();
					
				if($num!=0)
				{
					$currentNode = array();		
					
					while($rowData1=mysqli_fetch_array($ris1))
					{
						
						$nodeId=$rowData1['node_id'];
						$url = "http://".$rowData1['server'].":".$rowData1['port_name'];
						
						$dett = Array();
						array_push($dett ,$rowData1['node_id']); 
						array_push($dett ,$rowData1['name']);
						array_push($dett ,$rowData1['parent_code']);
						array_push($dett ,$url);

						
						$currentNode=[$nodeId => $dett];
						
						array_push($nodes,$currentNode);

					}
				}
				
				$json=json_encode($nodes);
			    echo $json;
	
				


?>