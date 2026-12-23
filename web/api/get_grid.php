<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

	require_once __DIR__ . "/../server/db_connection.php";

	////////////////////////////////////////////////////////
	//returns the network tree as xml
	////////////////////////////////////////////////////////
	$root= 'server';

	$rss = '<?xml version="1.0" encoding="utf-8"?>';
	$rss .= '';

	$quer= "SELECT * FROM nodes WHERE kind='server'";
	$result = mysqli_query($conn,$quer)or die ('query1 failed');
	$res = fetch_html($result);

	$id=$res['node_id'];
	$lat=$res['latitude'];
	$lng=$res['longitude'];

	$rss .= '<server>';

		$rss .= '<info>';
		
			$rss .= '<id>'.$id.'</id>';
			
			$rss .= '<lat>'.$lat.'</lat>';
					
			$rss .= '<lng>'.$lng.'</lng>';
		
		$rss .= '</info>';

		get_children($id,$rss);
		
	$rss .= '</server>';
	header("Content-Type: text/xml; charset=utf-8");
	echo $rss;

	function get_children($parent,&$rss2) 
	{
		global $conn;
					
						//find the children
						$result1 = mysqli_query($conn,"SELECT * FROM node_tree WHERE parent_code = '".db_escape($parent)."'") or die ('query2 failed');
						
						//number of children
						$numrows = mysqli_num_rows($result1);

						// if there are children
						if ($numrows != 0)
						{
							//for each child
							for ($x = 0; $x < $numrows; $x++)
							{
								//n-th child
								$resrow1 = mysqli_fetch_row($result1);
							
								//get the data of this child
								$quer= "SELECT * FROM nodes WHERE node_id='".db_escape($resrow1[1])."'";
								$result = mysqli_query($conn,$quer)or die ('query1 failed');
								$res = fetch_html($result);

								$id=$res['node_id'];
								$lat=$res['latitude'];
								$lng=$res['longitude'];

								//check whether it is in turn a parent
								$quer= "SELECT * FROM node_tree WHERE parent_code = '".db_escape($resrow1[1])."'";
								$resul = mysqli_query($conn,$quer) or die ('query3 failed');
								$numrows2 = mysqli_num_rows($resul);
								
								//if it is a parent
								if ($numrows2 != 0)
								{
									$rss2 .= '<gateway>';

											$rss2 .= '<info>';
											
												$rss2 .= '<id>'.$id.'</id>';
												
												$rss2 .= '<lat>'.$lat.'</lat>';
														
												$rss2 .= '<lng>'.$lng.'</lng>';
											
											$rss2 .= '</info>';

											get_children($resrow1[1],$rss2);
			
									$rss2 .= '</gateway>';
									
								}
								//otherwise
								else
								{
								    $rss2 .= '<node>';

											$rss2 .= '<info>';
											
												$rss2 .= '<id>'.$id.'</id>';
												
												$rss2 .= '<lat>'.$lat.'</lat>';
														
												$rss2 .= '<lng>'.$lng.'</lng>';
											
											$rss2 .= '</info>';
											
											//check whether probes are connected
											$quer2= "SELECT * FROM probe WHERE node_code = '".db_escape($id)."'";
											$result2 = mysqli_query($conn,$quer2) or die ('query3 failed');
											$numrows3 = mysqli_num_rows($result2);
											
											//if it is a parent
											if ($numrows3 != 0)
											{
												while($rowData2=fetch_html($result2))
												{								
														$probeId=$rowData2['probe_id'];
														$port_name=$rowData2['port_name'];
														$kind=$rowData2['kind'];
														$name=$rowData2['name'];
														$parameters=$rowData2['parameters'];
														
														
														$rss2 .= '<probe>';
														
															$rss2 .='<probeInfo>';
															
																$rss2 .='<probeId>'.$probeId.='</probeId>';
																$rss2 .='<port_name>'.$port_name.='</port_name>';
																$rss2 .='<kind>'.$kind.='</kind>';
																$rss2 .='<name>'.$name.='</name>';
																$rss2 .='<parameters>'.$parameters.='</parameters>';
																
															$rss2 .='</probeInfo>';
														
														$rss2 .= '</probe>';
														
												}
											}

									$rss2 .= '</node>';
									
									
									
								}
							   
							}
						}
						
					}
			



					
?>