 <?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			
			/////////////////////////////////////////////////////////////////////////////
			//returns the data about the operators (functions)
			/////////////////////////////////////////////////////////////////////////////
			require_once __DIR__ . "/../server/db_connection.php";


			$functionKind = $_GET['kind'];


			$resultString="";


			if($functionKind=="panelTree")
				
				$query1="SELECT * FROM functions";
			else
				$query1="SELECT * FROM functions WHERE kind!='video'";


			
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			

			if($num!=0)
			{

				// handle the first row of the result separately
				
				$rowData1=mysqli_fetch_array($ris1);
				
				$label=$rowData1['label'];
				$val=$rowData1['val'];
				$kind=$rowData1['kind'];
					
				$resultString.=$label.'$'.$val.'$'.$kind;
				
				// handle the other rows of the result
				
				while($rowData1=mysqli_fetch_array($ris1))
				{
					
					$label=$rowData1['label'];
					$val=$rowData1['val'];
					$kind=$rowData1['kind'];
					
					$resultString.=';'.$label.'$'.$val.'$'.$kind;

				}
			}
			
			
			echo $resultString;
			
	
	?>			