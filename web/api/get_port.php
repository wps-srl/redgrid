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
				
				$node = $_GET['id'];
				$query1="SELECT node_id FROM nodes where node_id='".db_escape($node)."'";
				$ris1=mysqli_query($conn,$query1) or die ('query1 failed');
				$num=mysqli_num_rows($ris1);
				
				$nodes =array();
					
				if($num!=0)
				{
					$currentNode = array();		
					
					while($rowData1=mysqli_fetch_array($ris1))
					{
						
						$nodeId=$rowData1['node_id'];
						
						$currentNode[$nodeId]= findProbes($nodeId);
						
						array_push($nodes,$currentNode);

					}
				}
				
				$json=json_encode($currentNode);
			    echo $json;
	

	
				function findProbes($nodeId)
				{
		global $conn;
					
					    $query2='SELECT probe_id,node_code,port_name,kind,name,parameters,reading FROM probe where node_code="'.db_escape($nodeId).'"';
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
										$reading=$rowData2['reading'];

										
										$currentProbe = [$kind,$name,$parameters,$port_name,$reading];
										
										array_push($probes,$currentProbe); 
										
								
								}
						}
						return $probes;
						
					
				}				


?>
