 <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
				require_once __DIR__ . "/../server/db_connection.php";

				///////////////////////////////////////////////////////////////
				// returns the list of nodes in the network, with their probes
				///////////////////////////////////////////////////////////////
				$id = $_GET['id'];

				$query1="SELECT node_id,kind FROM nodes,node_tree where node_id=child_code && parent_code='".db_escape($id)."'";
				$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
				$num=mysqli_num_rows($ris1);
				
				$nodes =array();
					
				if($num!=0)
				{
					$currentNode = array();		
					
					while($rowData1=mysqli_fetch_array($ris1))
					{
						
						$nodeId=$rowData1['node_id'];
						
						//if($rowData1['kind']=='node')
						//{
							$currentNode=[$nodeId => findProbes($nodeId)];
						//}
						//else 
						//{
						//	$currentNode=[$nodeId];
						//}	
						
						array_push($nodes,$currentNode);

					}
				}
				
				$json=json_encode($nodes);
			    echo $json;
	

	
				function findProbes($nodeId)
				{
		global $conn;
					
					    $query2='SELECT probe_id,node_code,port_name,kind,name,parameters FROM probe where node_code="'.db_escape($nodeId).'"';
						$ris2=mysqli_query($conn,$query2) or die ('query1 failed');
						$num2=mysqli_num_rows($ris2);
						$resultString2='';
						
						$probes=array();
						
						if($num2!=0)
						{
							
								$currentProbe = array();
								
								while($rowData2=mysqli_fetch_array($ris2))
								{
										$probeId=$rowData2['probe_id'];
										$port_name=$rowData2['port_name'];
										$kind=$rowData2['kind'];
										$name=$rowData2['name'];
										$parameters=$rowData2['parameters'];
										
										$currentProbe = [ $probeId => [$kind,$name,$parameters,$port_name]];
										
										array_push($probes,$currentProbe); 
										
								
								}
						}
						return $probes;
						
					
				}				


?>