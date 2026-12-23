<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
require_once __DIR__ . "/db_connection.php";

$query1="select s.node_code, s.name, s.port_name from probe s join nodes n on s.node_code=n.node_id";
								
								$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
								while($rowData1=fetch_html($ris1)){
									echo "<tr><td>" . $rowData1[0] . "</td><td>". $rowData1[1]  . "</td><td class='valTable' id='".$rowData1[0]."_".$rowData1[2]."_valTable'>0</td><td id='".$rowData1[0]."_".$rowData1[2]."_timeTable'></td> </tr>";
								}
?>  