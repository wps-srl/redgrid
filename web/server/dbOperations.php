<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

//connect to the DB
require_once __DIR__ . "/db_connection.php";

$type = $_POST['type'];
if ($type != "update")
    require_administrator();

if($type == 'update'){
    $queryn = "SELECT * FROM nodes where is_new='1'";
    $result = mysqli_query($conn,$queryn);
    // count the occurrences found in the db
    $numrowsn = mysqli_num_rows($result);

    echo "$numrowsn";
}else if($type == 'delete'){
    //get the plant fields from the post data 
    $codSyst = $_POST['id'];
    
    //$sql = "delete from nodes where node_id = '$codSyst'";
    //if(mysqli_query($conn,$sql, $link)){
    $sqlParent = "delete from node_tree where parent_code = '".db_escape($codSyst)."'";
    mysqli_query($conn,$sqlParent) or die ('Error deleting the node');
     
    $sqlChild = "delete from node_tree where child_code = '".db_escape($codSyst)."'";
    mysqli_query($conn,$sqlChild)or die ('Error deleting the node');

    echo json_encode('Node successfully removed!');


}else if($type == 'modify'){
    //get the plant fields from the post data 
    $codSyst = $_POST['id'];
    $name = $_POST['name'];
    $freq = $_POST['freq'];
    $lat = $_POST['lat'];
    $long = $_POST['long'];
   
    //$sql = "delete from nodes where node_id = '$codSyst'";
    //if(mysqli_query($conn,$sql, $link)){
        $sqlParent = "UPDATE nodes SET name='".db_escape($name)."', optimal_frequency='".db_escape($freq)."', latitude='".db_escape($lat)."', longitude='".db_escape($long)."' WHERE node_id = '".db_escape($codSyst)."'";
        mysqli_query($conn,$sqlParent);
        echo json_encode('Node successfully edited!');

}

?>



