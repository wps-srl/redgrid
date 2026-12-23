<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

require_once __DIR__ . "/db_connection.php";


$query1="select * from probe where port_name like 'AI%'";

$ris1=mysqli_query($conn,$query1) or die ('query1 failed '.  mysqli_error($conn));

while($rowData1=fetch_html($ris1))
{
	echo "<a class='list-group-item probe' href='#'><span>(".$rowData1[1]."-".$rowData1[2].")$rowData1[4]</span><i style='float:right'  class='fa fa-plus'></i></a>";
											      
}	
													

?>