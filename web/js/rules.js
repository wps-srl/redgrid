/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

$(document).ready( 
	
		function()
		{
			//setInterval(updateTable,10000);
			updateTable();

		});
		
		
function updateTable()
{
	
	//makes the simple nodes droppable
	$.ajax({			
			url:"server/query_rules.php?fun=1",
			success: 
			function(response)
			{
					
				$('#divTable').empty();
				$('#divTable').append(response);
				$('#commandsTable').dataTable(
				{
						  "bPaginate": true,
						  "bLengthChange": false,
						  "bFilter": false,
						  "bSort": true,
						  "bInfo": true,
						  "bAutoWidth": true
				});
					
			}
			
	});
	
}


function deleteRule(id)
{
	//alert(id);
	$.ajax({			
			url:"server/query_rules.php?fun=2&id="+id,
			success: 
			function(response)
			{
				var reply=confirm('are you sure you want to delete the command?');
				
				if (reply==true) 
				{
					updateTable();
					alert("Command successfully deleted");	
				}
	
			}
			
	});
	
}


	