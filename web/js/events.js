/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
$(document).ready( 
	
						function()
						{
										var typeSearch = $( "#slctSearch option:selected" ).val();
										var data= $("#reservation").val();
										var data2= $("#reservation2").val();
										changeEvents (data,data2,typeSearch);	
										
										//disable the second datepicker
										$("#reservation2").prop('disabled', true);
										$('#reservation2').datepicker('remove');
										
										if(typeSearch==5)
										{
											//disable the first datepicker
											$("#reservation").prop('disabled', true);
											$('#reservation').datepicker('remove');
										}
										
										
										//initialize the datepicker, day view
										$('#reservation').datepicker({
													format: "dd/mm/yyyy",
													language: "it",
													autoclose: true,
													endDate: Date()
												});
										
										
										// every time the select changes, update the settings
										$( "#slctSearch" ).change(
										
										function ()
										{
											var typeSearch = $( "#slctSearch option:selected" ).val();

											//initialize the datepicker, day view
											if(typeSearch==1)
											{
												
												$("#reservation2").prop('disabled', true);
												$('#reservation2').datepicker('remove');
												$('#reservation').datepicker('remove');
												// enable datepicker
												$("#reservation").prop('disabled', false);
												
												$('#reservation').datepicker({
													format: "dd/mm/yyyy",
													language: "it",
													autoclose: true,
													endDate: Date()
												});
												$('#reservation').datepicker('setDate',Date());
											}
											
											//initialize the datepicker, month view
											if(typeSearch==2)
											{
												$("#reservation2").prop('disabled', true);
												$('#reservation2').datepicker('remove');		
												$('#reservation').datepicker('remove');
												// enable datepicker
												$("#reservation").prop('disabled', false);
												
												$('#reservation').datepicker({
													format: "mm/yyyy",
													minViewMode: 1,
													language: "it",
													autoclose: true,
													endDate: Date()
												});
												$('#reservation').datepicker('setDate',Date());
											}

											//initialize the datepicker, year view
											if(typeSearch==3)
											{
												$("#reservation2").prop('disabled', true);
												$('#reservation2').datepicker('remove');
												$('#reservation').datepicker('remove');
												// enable datepicker
												$("#reservation").prop('disabled', false);
												$('#reservation').datepicker({
													format: "yyyy",
													minViewMode: 2,
													language: "it",
													autoclose: true,
													endDate: Date()
												});
												$('#reservation').datepicker('setDate',Date());
											}
											
											if(typeSearch==4)
											{
												// remove any previous datepicker2
												$('#reservation2').datepicker('remove');
												// enable datepicker2
												$("#reservation2").prop('disabled', false);
												
												// remove the datepicker and create it again
												$("#reservation").prop('disabled', false);
												$('#reservation').datepicker('remove');
												$('#reservation').datepicker({
													format: "dd/mm/yyyy",
													language: "it",
													autoclose: true,
													endDate: Date()
												});
												
												// set the datepicker to the current date
												$('#reservation').datepicker('setDate',Date());

												//create datepicker2
												$('#reservation2').datepicker({
													format: "dd/mm/yyyy",
													language: "it",
													autoclose: true,
													endDate: Date()
												});
												// set to the current date
												$('#reservation2').datepicker('setDate',Date());
											}
											
											//initialize the datepicker, view for all
											if(typeSearch==5)
											{
												$("#reservation2").prop('disabled', true);
												$('#reservation2').datepicker('remove');
												
												$("#reservation").prop('disabled', true);
												$('#reservation').datepicker('remove');
												
											}
											
											
										}
										                           );
											
						
			
										$("#search").bind("click",function (event)
										{
											// contains the type of search to run (by day, by month etc.)			
											var typeSearch = $( "#slctSearch option:selected" ).val();
											// contains the date for which events are updated
											var data= $("#reservation").val();
											var data2= $("#reservation2").val();
											
											//$("#kindInput").val('no event selected');
											
										
											changeEvents (data,data2,typeSearch);
											//changeDetails (data,data2,typeSearch);
										
										
										}
														);
								
								
												
						}
										
						
				);


		function changeEvents (data,data2,typeSearch) 
		{
		
		
				var fun=1;
				
				
				if(typeSearch==1)
					fun=1;
				if(typeSearch==2)
					fun=2;
				if(typeSearch==3)
					fun=3;
				if(typeSearch==4)
					fun=4;
				if(typeSearch==5)
					fun=5;
					
					
						$.ajax({			
						url:"server/query_events.php?fun="+fun+"&dat="+data+"&dat2="+data2,
						success: 
						function(response)
						{
							
							$("#divEvents").empty();
							$("#divEvents").append(response);
									
						}
						
			});
		}


	function changeDetails (id) 
	{
				
				//alert(id);
				
				$.ajax({			
				url:"server/query_events.php?fun=6&id="+id,
				success: 
					function(response)
					{
						
						$("#divForm").empty();
						$("#divForm").append(response);
						
					}
			
		});
			
	}
	


$(document).ready( 
	
		function()
		{
			
			setInterval(change,5000);
			//setInterval(changeTable (data,data2,typeSearch),5000);
			
		
		});
		
		function change()
		{
		
			var typeSearch = $( "#slctSearch option:selected" ).val();
			var data= $("#reservation").val();
			var data2= $("#reservation2").val();
			changeEvents (data,data2,typeSearch);
			//changeDetails (data,data2,typeSearch);

		
		}
		


