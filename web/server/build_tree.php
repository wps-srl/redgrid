<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

			// include the file containing the class
            require_once __DIR__ . "/db_connection.php";
            
            $tree = "";
            
            $tree .= "<div class='node-tree'>";//<ul id='tree'>";
            $tree .= "<ul>";
            //query to get all parent ids without duplicates
            //SELECT DISTINCT idParent FROM node_tree ORDER BY idParent ASC;
            $query = "SELECT DISTINCT parent_code FROM node_tree ORDER BY parent_code ASC";
            $result = mysqli_query($conn,$query);
            
            // count the occurrences found in the db
            $numrows = mysqli_num_rows($result);
            
            $queryNUM = "SELECT parent_code FROM node_tree ORDER BY parent_code ASC";
            $resultNUM = mysqli_query($conn,$queryNUM);
            
            // count the occurrences found in the db
            $numrowsNUM = mysqli_num_rows($resultNUM);
            
            if ($numrowsNUM == 0){
                //echo "Empty database!"; to be changed by creating a server node in node_tree
               
			    //add a query to get the server node id
                $que = "SELECT node_id FROM nodes WHERE kind='server'";
                $resserver = mysqli_query($conn,$que);
                $idserver = fetch_html($resserver);
                
				//query inserting the server node as parent with child 0
                $inspad = "INSERT INTO node_tree (parent_code, child_code) VALUES ('".db_escape($idserver[0])."', '0')";
                $resNodeTree = mysqli_query($conn,$inspad);
               
   			    $query = "SELECT DISTINCT parent_code FROM node_tree ORDER BY parent_code ASC";
                $result = mysqli_query($conn,$query);
                $numrows = mysqli_num_rows($result);
                for ($i = 0; $i < $numrows; $i++){
    
                    // get the content of each record found
                    $resrow = fetch_html($result);
                    $id = $resrow[0];
                    $query54= "SELECT * FROM node_tree WHERE child_code = '".db_escape($id)."'";
                    $result54 = mysqli_query($conn,$query54);
                    $numrows54 = mysqli_num_rows($result54);
                    if($numrows54 == 0 ){
                        //here and then in function get_children select kind, is_new and then check
                        $quer= "SELECT kind, is_new, optimal_frequency, name,latitude,longitude FROM nodes WHERE node_id = '".db_escape($id)."'";
                        $resul = mysqli_query($conn,$quer);
                        $res = fetch_html($resul);
                        if($res[1] == 0){
                        //echo "this type ".$res[0];
                        $tree .= "<li class='".$res[0]."' id='".$id." ".$res[2]." ".$res[4]." ".$res[5]."'> ".$res[3];
                        }else{
                            $tree .= "<li class='".$res[0]." is_new' id='".$id." ".$res[2]." ".$res[4]." ".$res[5]."'> ".$res[3];
                            //add a query that updates 1 to 0
                            //UPDATE nodes SET is_new='0' WHERE id='$id';
                            $qu = "UPDATE nodes SET is_new='0' WHERE node_id = '".db_escape($id)."'";
                            mysqli_query($conn,$qu);
                        }
                        get_children($id);
                        $tree .= "</li>";
                    }
                    
                }
            }else{
                
                //remove here the server row with child 0 from node_tree
                if($numrowsNUM > 1){
                    $sql = "DELETE FROM node_tree WHERE child_code='0'";
                    $resdelete = mysqli_query($conn,$sql);
                    $query = "SELECT DISTINCT parent_code FROM node_tree ORDER BY parent_code ASC";
                    $result = mysqli_query($conn,$query);
                    $numrows = mysqli_num_rows($result);
                }
                
                for ($i = 0; $i < $numrows; $i++){
    
                    // get the content of each record found
                    $resrow = fetch_html($result);
                    $id = $resrow[0];
                    $query54= "SELECT * FROM node_tree WHERE child_code = '".db_escape($id)."'";
                    $result54 = mysqli_query($conn,$query54);
                    $numrows54 = mysqli_num_rows($result54);
                    if($numrows54 == 0 ){
                        //here and then in function get_children select kind, is_new and then check
                        $quer= "SELECT kind, is_new, optimal_frequency, name,latitude,longitude FROM nodes WHERE node_id = '".db_escape($id)."'";
                        $resul = mysqli_query($conn,$quer);
                        $res = fetch_html($resul);
                        if($res[1] == 0){
                        //echo "this type ".$res[0];
                        $tree .= "<li class='".$res[0]."' id='".$id." ".$res[2]." ".$res[4]." ".$res[5]."'> ".$res[3];
                       
					   if($res[0] === "node")
						{
                            $q = "SELECT probe_id, port_name, name FROM probe WHERE node_code = '".db_escape($id)."'";
                            $r = mysqli_query($conn,$q);
                            $portCount = mysqli_num_rows($r);
                            if($portCount > 0){
                                $tree.= "<ul>";
                                for ($k = 0; $k < $portCount; $k++){
                                    $port_name = fetch_html($r);
                                    $tree .= "<li class='port_name' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
                                }
                                $tree.= "</ul>";
                            }
                            //$res = fetch_html($resul);
                        }
                        }else{
                            $tree .= "<li class='".$res[0]." is_new' id='".$id." ".$res[2]." ".$res[4]." ".$res[5]."'> ".$res[3];
                            //add a query that updates 1 to 0
                            //UPDATE nodes SET is_new='0' WHERE id='$id';
                            $qu = "UPDATE nodes SET is_new='0' WHERE node_id = '".db_escape($id)."'";
                            mysqli_query($conn,$qu);
                            if($res[0] === "node"){
                            $q = "SELECT probe_id, port_name, name, kind FROM probe WHERE node_code = '".db_escape($id)."'";
                            $r = mysqli_query($conn,$q);
                            $portCount = mysqli_num_rows($r);
                            if($portCount > 0){
                                $tree.= "<ul>";
                                for ($k = 0; $k < $portCount; $k++){
                                    $port_name = fetch_html($r);
					if ($port_name[3]=="video")
						$tree .= "<li class='port_nameV' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
					else
					     $tree .= "<li class='port_name' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
								  //$tree .= "<li class='port_''".$port_name[3]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
                                }
                                $tree.= "</ul>";
                            }
                            //$res = fetch_html($resul);
                            }
                        }
                        get_children($id);
                        $tree .= "</li>";
                    }
                    
                }
            }
            $tree .= "</ul>";
            $tree .= "</div>";
              
         

		 function get_children($parent) {
                
					global $conn;
                    //$query = "SELECT * FROM node_tree WHERE idParent = '".$id."' ORDER BY idChild ASC";
                    $result1 = mysqli_query($conn,"SELECT * FROM node_tree WHERE parent_code = '".db_escape($parent)."'");
                    //echo "processing id n. ".$parent;
                    $numrows = mysqli_num_rows($result1);
                    //echo '<ul>';
                    //echo '<li> node '.$parent.' </li>';
                    #for avoiding some errors
                    if ($numrows != 0){
                        $GLOBALS['tree'] .= "<ul>";
                        for ($x = 0; $x < $numrows; $x++){
                            #start the list
                            //echo '<ul>';
                            $resrow1 = fetch_html($result1);
                            $quer= "SELECT kind, is_new, optimal_frequency, name,latitude,longitude FROM nodes WHERE node_id = '".db_escape($resrow1[1])."'";
                            $resul = mysqli_query($conn,$quer);
                            $res = fetch_html($resul);
                            
							// if it is not a new node
                            if($res[1] == 0)
							{
								    // if it is a node print the probes
                                    #print the item, you can also make links out of these
                                    $GLOBALS['tree'] .= '<li class="'.$res[0].'" id="'.$resrow1[1].' '.$res[2].' '.$res[4].' '.$res[5].'"> '.$res[3];
                                    
									
									
									if($res[0] === "node")
									{
								
                                        $q = "SELECT probe_id, port_name, name,port_name,kind FROM probe WHERE node_code = '".db_escape($resrow1[1])."'";
                                        $r = mysqli_query($conn,$q);
                                        $portCount = mysqli_num_rows($r);
                                        if($portCount > 0){
                                            $GLOBALS['tree'].= "<ul>";
                                            for ($k = 0; $k < $portCount; $k++){
                                                $port_name = fetch_html($r);
							if ($port_name[4]=="video")
								$GLOBALS['tree'] .= "<li class='port_nameV' name='".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
							else

                                             	$GLOBALS['tree'] .= "<li class='port_name' name='".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
                                            }
                                            $GLOBALS['tree'].= "</ul>";
                                        }
                                    //$res = fetch_html($resul);
                                    }
									
									if($res[0] === "aggregator")
									{
								
                                        $q = "SELECT probe_id, port_name, name,port_name,kind FROM probe WHERE node_code = '".db_escape($resrow1[1])."'";
                                        $r = mysqli_query($conn,$q);
                                        $portCount = mysqli_num_rows($r);
                                        if($portCount > 0){
                                            $GLOBALS['tree'].= "<ul>";
                                            for ($k = 0; $k < $portCount; $k++){
                                                $port_name = fetch_html($r);
                                                //$GLOBALS['tree'] .= "<li class='port_name' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
												//$GLOBALS['tree'] .= "<li class='port_".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
							if ($port_name[4]=="video")
								$GLOBALS['tree'] .= "<li class='port_nameV' name='".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
							else	
								$GLOBALS['tree'] .= "<li class='port_name' name='".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
                                            }
                                            $GLOBALS['tree'].= "</ul>";
                                        }
                                    //$res = fetch_html($resul);
                                    }
									
									
                            }
							// if it is a new node
							else
							{
                                $GLOBALS['tree'] .= '<li class="'.$res[0].' is_new" id="'.$resrow1[1].' '.$res[2].' '.$res[4].' '.$res[5].'"> '.$res[3];
                                //add a query that updates 1 to 0
                                //UPDATE nodes SET is_new='0' WHERE id='$id';
                                $qu = "UPDATE nodes SET is_new='0' WHERE node_id = '".db_escape($resrow1[1])."'";
                                mysqli_query($conn,$qu);
								
                                if($res[0] === "node")
								{
							
                                    $q = "SELECT probe_id, port_name, name, kind FROM probe WHERE node_code = '".db_escape($resrow1[1])."'";
                                    $r = mysqli_query($conn,$q);
                                    $portCount = mysqli_num_rows($r);
                                    if($portCount > 0){
                                        $GLOBALS['tree'].= "<ul>";
                                        for ($k = 0; $k < $portCount; $k++){
                                            $port_name = fetch_html($r);
						if ($port_name[3]=="video")
							$GLOBALS['tree'] .= "<li class='port_nameV' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
						else
	                                            $GLOBALS['tree'] .= "<li class='port_name' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
                                        }
                                        $GLOBALS['tree'].= "</ul>";
                                    }
                                //$res = fetch_html($resul);
                                }
								
								if($res[0] === "aggregator")
								{
							
									$q = "SELECT probe_id, port_name, name,port_name,kind FROM probe WHERE node_code = '".db_escape($resrow1[1])."'";
									$r = mysqli_query($conn,$q);
									$portCount = mysqli_num_rows($r);
									if($portCount > 0){
										$GLOBALS['tree'].= "<ul>";
										for ($k = 0; $k < $portCount; $k++){
											$port_name = fetch_html($r);
											//$GLOBALS['tree'] .= "<li class='port_name' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
											//$GLOBALS['tree'] .= "<li class='port_".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
											if ($port_name[4]=="video")
												$GLOBALS['tree'] .= "<li class='port_nameV' name='".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
											else
												$GLOBALS['tree'] .= "<li class='port_name' name='".$port_name[4]."' id='".$port_name[0]." ".$port_name[1]."'> port ".$port_name[1].": ".$port_name[2]."</li>";
										}
										$GLOBALS['tree'].= "</ul>";
									}
								//$res = fetch_html($resul);
								}
                            }
                            
                            get_children($resrow1[1]);
                            $GLOBALS['tree'] .= '</li>';
                            #close the list
                            //echo '</ul>';
                    }
                    $GLOBALS['tree'] .= "</ul>";
                    
                    }
                    else{
                        $GLOBALS['tree'] .= "<ul></ul>";
                    }//echo '</ul>';       
            }

            echo $tree;
            
?>

