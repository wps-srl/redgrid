/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
var kind = "";
var portstart = getUrlParameter('port');
var idstart = getUrlParameter('id');

function getUrlParameter(sParam)
{
    var sPageURL = window.location.search.substring(1);
    var sURLVariables = sPageURL.split('&');
    for (var i = 0; i < sURLVariables.length; i++) 
    {
        var sParameterName = sURLVariables[i].split('=');
        if (sParameterName[0] == sParam) 
        {
            return sParameterName[1];
        }
    }
}          

$(document).ready(function()
{
     
		probeKind();
		listFunctions();
		
		$("#slcDirect").change(function()
		{
			var operator=$('#slcDirect').val();
			if(operator!="on" && operator!="of")
			{
				
				var val=$('#directValue').val("0");
				$("#directValue").prop('disabled', false);
			}
			else
			{
				
				var val=$('#directValue').val("");
				$("#directValue").prop('disabled', true);
				
			}
				
		});
		
		
		
		 $("#directCommand").click(function()
		 {
			 
			 	var operator=$('#slcDirect').val();
				var val=$('#directValue').val();

				$.post(
							"server/query_probe_details.php?fun=10&operator="+operator+"&val="+val+"&id="+idstart, // The server URL
							
							function(data) 
							{
								alert("Command successfully sent!");
								//$('#slcDirect').val("");
								$('#directValue').val("0");
							}
						);
			 
		 });
		 
		 
		
        
		// var nodeId = $("#nodeIdCompOverlay").val();
		//alert(portstart); 
    
        $.post(
                      "server/query_probe_details.php?fun=3&id="+idstart, // The server URL
                       function(data) {
                           var dataArray = data.split(",");
                           $("#codeCompOverlay").val(idstart);
                           $("#nodeIdCompOverlay").val(dataArray[0]);
                           $("#portCompOverlay").val(dataArray[1]);
                           $("#kindCompOverlay").val(dataArray[2]);
                           $("#nameCompOverlay").val(dataArray[3]);
                           $("#parametersCompOverlay").val(dataArray[4]);
                           
                           refresh_div();
                       } 
            );
    
        $('#tableNodes').dataTable({
          "bPaginate": true,
          "bLengthChange": false,
          "bFilter": false,
          "bSort": true,
          "bInfo": true,
          "bAutoWidth": true
        });

        //$("#VC").prop("checked", true);
        
        kind ="day";
        //$("#reservation").datepicker('remove'); //$( "#reservation" ).off();
        $( "#reservation" ).datepicker({format: "dd/mm/yyyy", autoclose: true, endDate: new Date()});
         var today = new Date();
                 var month = today.getMonth() + 1;
                 var me = "";
                 if(month < 10)
                     me = "0"+ month;
                 else
                     me = month;
                 var day = today.getDate();
                 var gi = "";
                 if(day < 10)
                     gi = "0"+ day;
                 else
                     gi = day;
                 $("#reservation").val(gi+"/"+me+"/"+today.getFullYear());
		
		//$("#reservation").datepicker('setDate', new Date());
       
	   $('#searchBy').change(function(){
            kind = $(this).val();
            if(kind === "day"){
                $("#reservation").datepicker('remove'); //$( "#reservation" ).off();
                $( "#reservation" ).datepicker({format: "dd/mm/yyyy",autoclose: true, endDate: new Date()});
            }else if(kind === "month"){
                $("#reservation").datepicker('remove');
                $( "#reservation" ).datepicker({ //month
                format: "mm/yyyy",
                viewMode: "months", 
                minViewMode: "months",autoclose: true, endDate: new Date()});
            }else if(kind === "year"){
                $("#reservation").datepicker('remove');
                $( "#reservation" ).datepicker({ //year
                format: " yyyy",
                viewMode: "years", 
                minViewMode: "years",autoclose: true, endDate: new Date()});
                }
        });
       
        $("#report").click(function(){
           var id = $("#codeCompOverlay").val();
            var dat = "";
            var dat2 = "";
            if($("#reservation").val() === "")
			{
                 //dat = "none";
                 var today = new Date();
                 var month = today.getMonth() + 1;
                 var me = "";
                 if(month < 10)
                     me = "0"+ month;
                 else
                     me = month;
                 var day = today.getDate();
                 var gi = "";
                 if(day < 10)
                     gi = "0"+ day;
                 else
                     gi = day;
            }else
			{
                dat = $("#reservation").val();
			}
           
		   
            $.post(
                      "server/ReportCSV.php?fun=1&id="+$("#nodeIdCompOverlay").val()+"&data="+dat+"&kind="+kind.trim()+"&data2="+dat2, // The server URL
                       function(data) {
                            window.open( data );
                       } 
            );
        });
        
         setInterval(refresh_div,60000);
 
        
        //make the click function for the #search button etc.
        $("#search").click(function()
		{
            var id = $("#codeCompOverlay").val();
            var dat = "";
            if($("#reservation").val() === ""){
                 dat = "none";
                 var today = new Date();
                 var month = today.getMonth() + 1;
                 var me = "";
                 if(month < 10)
                     me = "0"+ month;
                 else
                     me = month;
                 var day = today.getDate();
                 var gi = "";
                 if(day < 10)
                     gi = "0"+ day;
                 else
                     gi = day;
                 $("#reservation").val(me+"/"+gi+"/"+today.getFullYear());
                 $("#chartTitleText").html("Signals received today:");//add today to the chart title here
            }else{
                dat = $("#reservation").val();
                $("#chartTitleText").html("Signals received on "+ dat+":");
				}
            $("#tableNodes_wrapper").remove();
            $("#tableNodes").remove();// remove #tableNodes here and then append it to another id $("#nodes").remove();
			var nodeId = $("#nodeIdCompOverlay").val();
			//startup
            $.post(
                      "server/query_probe_details.php?fun=1&id="+nodeId+"&dat="+dat+"&tip="+kind.trim()+"&port="+portstart, // The server URL
                       function(data) {
                           
                           $("#appendtable").append(data);
                           $('#tableNodes').dataTable({
                            "bPaginate": true,
                            "bLengthChange": false,
                            "bFilter": false,
                            "bSort": true,
                            "bInfo": true,
                            "bAutoWidth": true
                          });
                       }
            );
            var nodeId = $("#nodeIdCompOverlay").val();
			//alert(nodeId);
            //click call
            $.post(
              
                      "server/query_probe_details.php?fun=2&id="+nodeId+"&dat="+dat+"&port="+portstart+"&tip="+kind.trim(),
                       function(data) 
					   {

                           $('#myLineChart').remove();
                           $("#box-chart").append('<canvas id="myLineChart" width="480px" height="380px"></canvas>')
                           
                           var valuesList = data.split(":");
                                valuesList = valuesList[1];
                                valuesList = valuesList.replace("[","");
                                valuesList = valuesList.replace("]","");
                                valuesList = valuesList.split(",");
                                var d = [];
                              if(kind === "day"){
                                for (i=0;i<24;i++)
                                {
                                         d.push(valuesList[i]);
                                         
                                }

                                var data = { 

                                labels: [0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23], 
                                datasets: [ 
                                        { 
                                                label: "data sent in a day", 
                                                fillColor: "rgba(99,240,220,0.2)", 
                                                strokeColor: "rgba(99,240,220,1)", 
                                                pointColor: "rgba(99,240,220,1)", 
                                                pointStrokeColor: "#fff", 
                                                pointHighlightFill: "#fff", 
                                                pointHighlightStroke: "rgba(220,220,220,1)", 
                                                data:d
                                        }, 

                                ] 
                        }; 
                        
                        }else if(kind === "month"){
                                for (i=0;i<31;i++)
                                {
                                         d.push(valuesList[i]);
                                         
                                }
                               
                                var da = dat.split("/");
                                var lab = "";
                                if(da[0] === "02"){
                                    if(da[1] % 400 === 0 || (da[1] % 100 !== 0 && da[1] % 4 === 0))
                                        lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29];
                                    else
                                        lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28];
                                }else if(da[0] === "04" || da[0] === "06" || da[0] === "09" || da[0] === "11"){
                                    lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30];
                                }else{
                                    lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31];
                                }
                                
                                var data = { 
                                    
                                labels: lab,//[1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31], 
                                datasets: [ 
                                        { 
                                                label: "data sent in a month", 
                                                fillColor: "rgba(99,240,220,0.2)", 
                                                strokeColor: "rgba(99,240,220,1)", 
                                                pointColor: "rgba(99,240,220,1)", 
                                                pointStrokeColor: "#fff", 
                                                pointHighlightFill: "#fff", 
                                                pointHighlightStroke: "rgba(220,220,220,1)", 
                                                data:d
                                        }, 

                                ] 
                        }; 
                        
                        }else if(kind === "year"){
                                for (i=0;i<12;i++)
                                {
                                         d.push(valuesList[i]);
                                         
                                }

                                var data = { 

                                labels: [1,2,3,4,5,6,7,8,9,10,11,12], 
                                datasets: [ 
                                        { 
                                                label: "data sent in a year", 
                                                fillColor: "rgba(99,240,220,0.2)", 
                                                strokeColor: "rgba(99,240,220,1)", 
                                                pointColor: "rgba(99,240,220,1)", 
                                                pointStrokeColor: "#fff", 
                                                pointHighlightFill: "#fff", 
                                                pointHighlightStroke: "rgba(220,220,220,1)", 
                                                data:d
                                        }, 

                                ] 
                        }; 
                        
                        }
                        // Get the 2D context of the Canvas where the chart is shown 
                        var ctx = document.getElementById("myLineChart").getContext("2d"); 
                        
                        // Creates the chart and shows the data 
    
                        var myLineChart = new Chart(ctx).Line(data, {responsive: true, scaleShowGridLines : false}); 
                        
                        }
       
            );
    
        });
        
        

        
    });
    
    function refresh_div() {
                
                var id = $("#codeCompOverlay").val();
				var port_name = $("#portCompOverlay").val();
            var dat = "";
            if($("#reservation").val() === ""){
                 
                 dat = "none";
                 var today = new Date();
                 var month = today.getMonth() + 1;
                 var me = "";
                 if(month < 10)
                     me = "0"+ month;
                 else
                     me = month;
                 var day = today.getDate();
                 var gi = "";
                 if(day < 10)
                     gi = "0"+ day;
                 else
                     gi = day;
                 //$("#reservation").val(me+"/"+gi+"/"+today.getFullYear());
                 $("#chartTitleText").html("Signals received today:");//add today to the chart title here
            }else{
                dat = $("#reservation").val();
                $("#chartTitleText").html("Signals received on "+ dat+":");
				}
           

			$("#tableNodes_wrapper").remove();
            $("#tableNodes").remove();// remove #tableNodes here and then append it to another id $("#nodes").remove();
			//reflesh
			var nodeId = $("#nodeIdCompOverlay").val();
            $.post(
                      "server/query_probe_details.php?fun=1&id="+nodeId+"&dat="+dat+"&tip="+kind.trim()+"&port="+portstart, // The server URL
                       function(data) {
                           
                           $("#appendtable").append(data);
                           $('#tableNodes').dataTable({
                            "bPaginate": true,
                            "bLengthChange": false,
                            "bFilter": false,
                            "bSort": true,
                            "bInfo": true,
                            "bAutoWidth": true
                          });
                       }
            );
    
			//all'startup
			var nodeId = $("#nodeIdCompOverlay").val();
            $.post(
                    
					   "server/query_probe_details.php?fun=2&id="+nodeId+"&dat="+dat+"&port="+port_name+"&tip="+kind.trim(), // The server URL
                       function(data) {
                          
                           $('#myLineChart').remove();
                           $("#box-chart").append('<canvas id="myLineChart" width="480px" height="380px"></canvas>')
                           
                           var valuesList = data.split(":");
                                valuesList = valuesList[1];
                                valuesList = valuesList.replace("[","");
                                valuesList = valuesList.replace("]","");
                                valuesList = valuesList.split(",");
                                var d = [];
                              if(kind === "day"){
                                for (i=0;i<24;i++)
                                {
                                         d.push(valuesList[i]);
                                         
                                }

                                var data = { 

                                labels: [0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23], 
                                datasets: [ 
                                        { 
                                                label: "data sent in a day", 
                                                fillColor: "rgba(99,240,220,0.2)", 
                                                strokeColor: "rgba(99,240,220,1)", 
                                                pointColor: "rgba(99,240,220,1)", 
                                                pointStrokeColor: "#fff", 
                                                pointHighlightFill: "#fff", 
                                                pointHighlightStroke: "rgba(220,220,220,1)", 
                                                data:d
                                        }, 

                                ] 
                        }; 
                        
                        }else if(kind === "month"){
                                for (i=0;i<31;i++)
                                {
                                         d.push(valuesList[i]);
                                         
                                }
                               
                                var da = dat.split("/");
                                var lab = "";
                                if(da[0] === "02"){
                                    if(da[1] % 400 === 0 || (da[1] % 100 !== 0 && da[1] % 4 === 0))
                                        lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29];
                                    else
                                        lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28];
                                }else if(da[0] === "04" || da[0] === "06" || da[0] === "09" || da[0] === "11"){
                                    lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30];
                                }else{
                                    lab = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31];
                                }
                                
                                var data = { 
                                    
                                labels: lab,//[1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31], 
                                datasets: [ 
                                        { 
                                                label: "data sent in a month", 
                                                fillColor: "rgba(99,240,220,0.2)", 
                                                strokeColor: "rgba(99,240,220,1)", 
                                                pointColor: "rgba(99,240,220,1)", 
                                                pointStrokeColor: "#fff", 
                                                pointHighlightFill: "#fff", 
                                                pointHighlightStroke: "rgba(220,220,220,1)", 
                                                data:d
                                        }, 

                                ] 
                        }; 
                        
                        }else if(kind === "year"){
                                for (i=0;i<12;i++)
                                {
                                         d.push(valuesList[i]);
                                         
                                }

                                var data = { 

                                labels: [1,2,3,4,5,6,7,8,9,10,11,12], 
                                datasets: [ 
                                        { 
                                                label: "data sent in a year", 
                                                fillColor: "rgba(99,240,220,0.2)", 
                                                strokeColor: "rgba(99,240,220,1)", 
                                                pointColor: "rgba(99,240,220,1)", 
                                                pointStrokeColor: "#fff", 
                                                pointHighlightFill: "#fff", 
                                                pointHighlightStroke: "rgba(220,220,220,1)", 
                                                data:d
                                        }, 

                                ] 
                        }; 
                        
                        }
                        // Get the 2D context of the Canvas where the chart is shown 
                        var ctx = document.getElementById("myLineChart").getContext("2d"); 
                        
                        // Creates the chart and shows the data 
    
                        var myLineChart = new Chart(ctx).Line(data, {responsive: true, scaleShowGridLines : false}); 
                        
                        }
       
            );
    
};

function listFunctions()
{
			
		 $.post(
				"server/query_probe_details.php?fun=9&kind=actuation", // The server URL
				
				function(data) 
				{
                  
    				$("#slcDirect").append(data);
					//$("#ulop").append(d[1]);
					
				}
			);
	
}

function probeKind()
{
	
	$.post(
				"server/query_probe_details.php?fun=11&id="+idstart, // The server URL
				
				function(data) 
				{
                    //alert(data);
					if(data.indexOf("output")>-1)
					{
						$('#colDirectCommand').show();
					}
					else
					{
						$('#colDirectCommand').hide();
					}
    				
				}
			);
	
}

