/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
$(document).ready(function(){


	$.ajax({			
		url:"server/query_virtual.php",
		success: 
			function(li)
			{
				$("#nodeList").append(li);	
				
				    $('#nodeList').btsListFilter('#searchinput', {itemChild: 'span', initial : false});
					$(".probe").click(function(){
						
							$("#probesText").val($(this>'span').text()+";");
						

					});

			}
				
		}); 

	


});