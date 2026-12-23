<?php
/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
			require_once __DIR__ . "/../server/db_connection.php";

			/////////////////////////////////////////////////////////////////////////////
			//returns the data sent by a node in the given time range
			/////////////////////////////////////////////////////////////////////////////
			
		
			
			// first date of the range
			
			
			
			$resultString="";
			
			$query1="select count(*) as n from signals";
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			if($num!=0)
			{
				// handle the first row of the result separately				
				$rowData1=mysqli_fetch_array($ris1);
				$count=$rowData1['n'];
				$resultString.=$count;
			}
			
			$query1="select count(*) as n from nodes";
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			if($num!=0)
			{
				// handle the first row of the result separately				
				$rowData1=mysqli_fetch_array($ris1);
				$count=$rowData1['n'];
				$resultString.=";".$count;
			}
			
			$query1="select count(*) as n from probe";
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			if($num!=0)
			{
				// handle the first row of the result separately				
				$rowData1=mysqli_fetch_array($ris1);
				$count=$rowData1['n'];
				$resultString.=";".$count;
			}
			
			$query1="select count(*) as n from nodes where status='online'";
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			if($num!=0)
			{
				// handle the first row of the result separately				
				$rowData1=mysqli_fetch_array($ris1);
				$count=$rowData1['n'];
				$resultString.=";".$count;
			}
			
			$query1="select count(*) as n from nodes where status='offline'";
			$ris1=@mysqli_query($conn,$query1) or die (mysqli_error($conn));
			$num=mysqli_num_rows($ris1);
			if($num!=0)
			{
				// handle the first row of the result separately				
				$rowData1=mysqli_fetch_array($ris1);
				$count=$rowData1['n'];
				$resultString.=";".$count;
			}
			
			
			
			echo $resultString;
	?>						