  <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";
	?>

    <?php
			
			/////////////////////////////////////////////////////////////////////////////
			//returns the events generated in the given time range
			/////////////////////////////////////////////////////////////////////////////
	

			$id=$_GET["id"];

			$resultString="";

 
			
			$query1="select e.inserted_at from events e join rules a on e.id_rule = a.id where a.ref_node='".db_escape($id)."' and event_type like '%al%' order by inserted_at desc limit 0,1";

		
			$ris1=mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				echo $rowData1[0];
				
				
				
				

				
				// handle the other rows of the result
				
				
			}else			
			
				echo "ND";
			
	
	?>	