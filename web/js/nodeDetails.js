/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
var kind = "";
var idstart = getUrlParameter('id');
var generatedStreams="";
var closePort="";
var closeAddress="";
var userNameClose="";
var passwordClose="";
var generatedStream=0;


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


		//when the page is closed, stop the streaming
		window.onbeforeunload = function()
		{
			if(generatedStream==1)
			{
			
				//alert('Goodbye!');
			 	$.ajax({			
				url:"server/query_node_details.php?fun=9&generatedList="+generatedStreams+"&ports="+closePort+"&addresses="+closeAddress+"&userName="+userNameClose+"&password="+passwordClose,
				success: 
						
					function(response)
					{
						
					}
					
				}); 
			
			}
			
			
		} 
		 

        $.post
		(
                      "server/query_node_details.php?fun=3&id="+idstart, // The server URL
                       function(data) 
					   {
                           var dataArray = data.split(",");
                           $("#codeCompOverlay").val(idstart);
                           $("#nameCompOverlay").val(dataArray[0]);
                           $("#latitude").val(dataArray[1]);
                           $("#longitude").val(dataArray[2]);
                           $("#ipAddress").val(dataArray[3]);
                           $("#codCompOverlay").val(dataArray[4]);
                           $("#typeNode").val(dataArray[5]);

						   //alert(dataArray[5]);
                          
						   
						   if(dataArray[5]=="server" || dataArray[5]==="aggregator")
						   {
							    $('#divSearch').show();
								refresh_div();
								refresh_divVideo();
								//alert("hello");
								
																
						   }
						   else
						   {
								refresh_div();
								$('#divSearch').show();
						   }
									
						} 
        );
    
		// handles the date picker
        kind ="day";
        //$("#reservation").datepicker('remove'); //$( "#reservation" ).off();
        $( "#reservation" ).datepicker({format: "dd/mm/yyyy", autoclose: true, endDate: new Date()});
        
        $('#searchBy').change(function(){
            kind = $(this).val();
            if(kind === "day"){
                $("#reservation").val("");
                $("#reservation").datepicker('remove'); //$( "#reservation" ).off();
                $( "#reservation" ).datepicker({format: "dd/mm/yyyy",autoclose: true, endDate: new Date()});
            }else if(kind === "month"){
                $("#reservation").val("");
                $("#reservation").datepicker('remove');
                $( "#reservation" ).datepicker({ //month
                format: "mm/yyyy",
                viewMode: "months", 
                minViewMode: "months",autoclose: true, endDate: new Date()});
            }else if(kind === "year"){
                $("#reservation").val("");
                $("#reservation").datepicker('remove');
                $( "#reservation" ).datepicker({ //year
                format: " yyyy",
                viewMode: "years", 
                minViewMode: "years",autoclose: true, endDate: new Date()});
                }
        });
		
		
        
		//handles the report generation
        $("#report").click(function(){
           var id = $("#codeCompOverlay").val();
            var dat = "";
            var dat2 = "";
            if($("#reservation").val() === ""){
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
            }else{
                dat = $("#reservation").val();
        }
           
            $.post(
                      "server/ReportCSV.php?fun=1&id="+id+"&data="+dat+"&kind="+kind.trim()+"&data2="+dat2, // The server URL
                       function(data) {
                           alert(data);
                       } 
            );
        });
        
		
	
            
	           
       
     
        //Search button
        $("#search").click(function()
		{
				refresh_div();	
				refresh_divVideo();
        });//closing post fun 5
        
		
		// builds the map
        $.ajax({
		
			url:"server/query_node_details.php?fun=4&id="+idstart,
			success: 
				
				function(response)
				{
				  
					// the coordinates can be negative
					var measurement = (/LatLng\(([-0-9.]+),([-0-9.]+)\)/.exec(response) || []).slice(1);
					if (measurement.length != 2 || !window.google)
						return;
					var latlng = new google.maps.LatLng(measurement[0], measurement[1]);	
                    
				
					// map definition
					var myOptions = {
					zoom: 6,
					center: latlng,
					mapTypeId: google.maps.MapTypeId.ROADMAP,
					mapTypeControlOptions: {style: google.maps.MapTypeControlStyle.HORIZONTAL_BAR}
									 }
					var mymap = new google.maps.Map(document.getElementById("map"), myOptions);		
					var marker = new google.maps.Marker({ position: latlng, map: mymap, title: measurement.toString()});
			
				}
		});
});



function streamingVideo(rowData,videoNodeId)
{
	

		$.ajax({			
		
		url:"server/query_node_details.php?fun=7&id="+idstart+"&videoNodeId="+videoNodeId,
		success: 
				
			function(response)
			{
				//alert(response);
				//alert(response.indexOf("failure"));
				if(response.indexOf("failure")==-1)
				{
					//alert("here");
					
					$("#boxStream"+rowData).empty();
					
					$("#boxStream"+rowData).append('<center><img id="imgLoadStreaming'+rowData+'" style="-webkit-user-select: none;" src="./img/loading.svg"></center>');
					
					$("#boxStream"+rowData).append('<img id="imgStreaming'+rowData+'" style="-webkit-user-select: none; width:100%; display:none" src="'+response+'">');
					
					temp=response.split(":");
					var address=temp[0];
					var port_name=temp[1];
					var userName=temp[2];
					var password=temp[3];
					
					// if the first streaming is being opened
					if(generatedStream==0)
					{
						generatedStreams=generatedStreams+videoNodeId;
						closePort=closePort+port_name;
						closeAddress=closeAddress+address;
						userNameClose=userNameClose+userName;
						passwordClose=passwordClose+password;
						//closeAddress="127.0.0.1";
					}
					else
					{
						closePort=closePort+"-"+port_name;
						closeAddress=closeAddress+"-"+address;
						//closeAddress=closeAddress+"-"+"127.0.0.1";
						generatedStreams=generatedStreams+"-"+videoNodeId;
						userNameClose=userNameClose+"-"+userName;
						passwordClose=passwordClose+"-"+password;
						
					}
					
					generatedStream=1;
					
					//alert(generatedStreams);
					//alert(closePort);
					//alert(closeAddress);
					
					
					var intervalId=setInterval(function() {statusStreaming(address,port_name,rowData,intervalId,videoNodeId,userName,password)},5000);
					//intervalId=setInterval(statusStreaming,5000);
					$("#pError"+rowData).hide();
					
										
					// while the streaming loads a loading gif is shown
					// check via ajax every 5 seconds whether the action row that opens the stream was deleted
					// once deleted, hide the loading gif and show the stream as done now
				}
				else
				{
					$("#pError"+rowData).show();
				}
				
				
			}
			
		});
		
		
		
		

}


function statusStreaming(address,port_name,rowData,intervalId,videoNodeId,userName,password)
{
	//var address="testValue";
	
	$.ajax({			
		url:"server/query_node_details.php?fun=8&address="+address+"&port_name="+port_name+"&videoNodeId="+videoNodeId+"&userName="+userName+"&password="+password,
		success: 
				
			function(response)
			{
				//alert(response+" "+port_name);
				if(response.indexOf("connected")>-1)
				{
					//alert("hide"+rowData);
					$("#imgLoadStreaming"+rowData).hide();		
					clearInterval(intervalId);
					$("#imgStreaming"+rowData).show();
				}
			
			}
			
		});
}
	
	
	
function refresh_divVideo()
{
	var id = $("#codeCompOverlay").val();
	//alert(id);
	$("#appendRow").empty();
        
    $.post("server/query_node_details.php?fun=6&id="+id, 
		
		function(response) 
		{
			//response.replace(" ","");
			var nodes=response.split(",");
			var count = nodes.length-1;
			//alert(response);
			//alert(nodes[0]);
			
			for(var i=0; i<count; i++)
			{
				var node = nodes[i];
				//var node="a£b£c";
				var valuesList = node.split("#");
				
				//alert(node);
				//alert(valuesList[0]);
				
				
				var nodeName= valuesList[0];
				//alert(valuesList[0]);
				//alert(valuesList[1]);
				var latitude= valuesList[1];
				var longitude= valuesList[2];
				var frequency= valuesList[3];
				var kind= valuesList[4];
				var nodeId= valuesList[5];
				//alert(nodeId);
				var address= valuesList[6];
				
								
				$("#appendRow").append('<div class="row" id="rowVideo'+i+'"> <div class="box box-warning" id="box-widget"><div class="box-header with-border"><h3 class="box-title"> name: '+nodeName+' </h3> </div> <div class="box-body" id="boxRow'+i+'"></div> </div> </div>');
				
				$("#boxRow"+i).append('<div class="col-md-6" > <div class="box box-success"> <div class="box-header with-border bg-success"> <i class="ion-information-circled"></i><h3 class="box-title">&nbsp Video node info</h3> </div> <div class="box-body" id="boxTable'+i+'">  </div> </div> </div>');
				
				 var userKind= $("#param").text();
	  
				if(userKind=="system")
				{
					 // alert(nodeId);
					  $("#boxRow"+i).append('<div class="col-md-6"> <div class="box box-success"> <div class="box-header with-border bg-success"> <i class="ion-information-circled"></i><h3 class="box-title">&nbsp Streaming video</h3> </div> <div class="box-body" id="boxStream'+i+'"  style="min-height:400px;"> <center><button type="button" id="btnPlayStreaming'+i+'" name="'+i+'" class="btn-lg btn-info" style="margin-top:130px;"  onclick="streamingVideo('+i+',\''+nodeId+'\');"><i class="fa fa-toggle-right"></i></button></center> </div> </div> </div>');
					  $("#boxRow"+i).append("<center><p id='pError"+i+"' style='display:none;'>An error occurred while loading the streaming</p><center>");
				}
				else
				{
					  
					   $("#boxRow"+i).append('<div class="col-md-6"> <div class="box box-success"> <div class="box-header with-border bg-success"> <i class="ion-information-circled"></i><h3 class="box-title">&nbsp Streaming video</h3> </div> <div class="box-body" id="boxStream'+i+'" style="min-height:400px;"><center><h3>You do not have permission to view the video streaming</h3></center></div> </div> </div>');
					  
				}
				
						
				
				$("#boxTable"+i).append('<form role="form"> <div class="row"> <div class="col-md-12"> <div class="form-group"> <label for="nodeId">Node ID:</label> <input type="text" class="form-control" id="nodeIdCompOverlay'+i+'" disabled name="nodeId" value=""/> <span id = "error_idNode"></span> </div> </div> </div> <div class="row"> <div class="col-md-12"> <div class="form-group"> <label for="port_name">Name:</label> <input type="text" class="form-control" id="nameCompOverlay'+i+'" disabled name="port_name" value=""/> <span id = "error_port"> </span> </div> </div> </div> <div class="row"> <div class="col-md-12"> <div class="form-group"> <label for="kind">Latitude:</label> <input type="text" class="form-control" id="latitudeCompOverlay'+i+'" disabled name="kind" value=""/><span id = "error_kind"></span> </div> </div> </div> <div class="row"> <div class="col-md-12">  <div class="form-group"> <label for="name">Longitude:</label><input type="text" class="form-control" id="longitudeCompOverlay'+i+'" disabled name="name" value=""/><span id = "error_name"></span>	</div> </div> </div> <div class="row"> <div class="col-md-12"> <div class="form-group">	<label for="parameters">IP address:</label><input type="text" class="form-control" id="addressCompOverlay'+i+'" disabled name="parameters" value=""/>	<span id = "error_parameters"></span></div> </div></div> <div class="row"> <div class="col-md-12">  <div class="form-group"> <label for="name">Optimal frequency:</label><input type="text" class="form-control" id="frequencyCompOverlay'+i+'" disabled name="name" value=""/><span id = "error_name"></span>	</div> </div> </div> <div class="row"> <div class="col-md-12">  <div class="form-group"> <label for="name">Type: </label><input type="text" class="form-control" id="kindCompOverlay'+i+'" disabled name="name" value=""/><span id = "error_name"></span>	</div> </div> </div>	</form>');

				//add the data to the table
				$("#nodeIdCompOverlay"+i).val(nodeId);
				$("#nameCompOverlay"+i).val(nodeName);
				$("#latitudeCompOverlay"+i).val(latitude);
				$("#longitudeCompOverlay"+i).val(longitude);
				$("#addressCompOverlay"+i).val(address);		
				$("#frequencyCompOverlay"+i).val(frequency);
				$("#kindCompOverlay"+i).val(kind);

				
			}
					
		}
	);
	
	
	
}


// function refresh_probe_table(id,probePort,count)
// {
	
	// for(var i=0; i<count; i++)
	// {
		
	// }
	
// }
	
	
function refresh_div() 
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
                 //$("#reservation").val(me+"/"+gi+"/"+today.getFullYear());
                 $("[id*='chartTitle']").html("Signals received today:");//add today to the chart title here
            }else{
                dat = $("#reservation").val();
                $("[id*='chartTitle']").html("Signals received on "+ dat+":");
        }
            
            //$("#tableNodes").remove();// remove #tableNodes here and then append it to another id $("#nodes").remove();
            
        //$("div[id*='row']").remove();
        $("#appendRow").empty();
        
        $.post("server/query_node_details.php?fun=5&id="+id, // The server URL
            function(data) {
                
            var ports = data.split(",");
            var count = ports.length-1;
            var chartIndex = 0;
            var tableIndex = 0;
            //var datasets = [];
			
			if(count==0)
			    $('#divSearch').hide();
			
			
            for(i=0; i<count; i++){
                
            $("#appendRow").append("<div class='row' id='row"+i+"'></div>"); 
            
            var port = ports[i].split("-");
			//alert(ports[i]);
			//alert(port);
            
					$("#row"+i).append('<div class="col-lg-12"><div class="box box-warning" id="box-widget"><div class="box-header with-border"><h3 class="box-title">'+port[1]+'</h3><div class="box-tools pull-right"><button class="btn btn-box-tool" data-widget="collapse" id="closeOverlay'+i+'" data-toggle="tooltip" title="Collapse"><i class="fa fa-minus"></i></button></div></div><div class="box-body" id="box'+i+'"></div></div></div>');
					
					$("#box"+i).append('<div class="col-md-6" ><div class="box box-danger"><div class="box-header with-border bg-danger"><i class="ion-stats-bars"></i> <h3 class="box-title" id="chartTitleText'+i+'">Signals received:</h3></div><div class="box-body" id="box-chart'+i+'"><canvas id="myLineChart'+i+'" width="480px" height="380px"></canvas></div></div></div>');

				$.post(
               
                      "server/query_node_details.php?fun=2&id="+id+"&dat="+dat+"&tip="+kind.trim()+"&port="+port[0], // The server URL
                       function(data) {
                           
					
						   
                           $('#myLineChart'+chartIndex).remove();
                           $("#box-chart"+chartIndex).append('<canvas id="myLineChart'+chartIndex+'" width="480px" height="380px"></canvas>');
                           
                           var valuesList = data.split(":");
                                valuesList = valuesList[1];
                                valuesList = valuesList.replace("[","");
                                valuesList = valuesList.replace("]","");
                                valuesList = valuesList.split(",");
                                var d = [];
                              if(kind === "day")
							  {
                                for (j=0;j<24;j++)
                                {
                                         d.push(valuesList[j]);
                                         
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
                                        } 

                                ] 
                        }; 
                        //datasets[i] = d;
                        //alert(datasets[i]+" "+d);
                        }else if(kind === "month"){
                                for (j=0;j<31;j++)
                                {
                                         d.push(valuesList[j]);
                                         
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
                                        }

                                ] 
                        }; 
                        //datasets.push(d);
                        }else if(kind === "year"){
                                for (j=0;j<12;j++)
                                {
                                         d.push(valuesList[j]);
                                         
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
                                        }

                                ] 
                        }; 
                        //datasets.push(d);
                        }
                        // Get the 2D context of the Canvas where the chart is shown
                        //var idc = "div#box-chart"+chartIndex;
                        //var idcanvas = $(idc).html();
                        //alert(idc);
                        var ctx = document.getElementById("myLineChart"+chartIndex).getContext("2d"); 
                        //var ctx = $("#box-chart"+i).closest("canvas").get(0).getContext('2d');
                        //var ctx = document.querySelector('[id*="myLineChar"]').getContext("2d"); 
                        // Creates the chart and shows the data 
                        
                        var myLineChart = new Chart(ctx).Line(data, {responsive: true, scaleShowGridLines : false, maintainAspectRatio: false}); 
                        chartIndex++;
                        }
       
            );
    
			$("#box"+i)
		.append('<div class="col-md-6" ><div class="box box-warning"><div class="box-header with-border bg-warning"><i class="ion-stats-bars"></i> <h3 class="box-title">&nbsp Signals sent by the node</h3></div><div class="box-body" id="appendtable'+i+'"><table id="tableNodes'+i+'" class="table table-bordered table-hover"><thead><tr><th>ID</th><th>Node ID</th><th>Data sent</th><th>Transmission date</th></tr></thead><tbody id="nodes'+i+'"></tbody></table></div></div></div>');
    
            $("#tableNodes"+i+"_wrapper").remove();
            //$("#tableNodes"+i).remove();// remove #tableNodes here and then append it to another id $("#nodes").remove();
            $.post(
                      "server/query_node_details.php?fun=1&id="+id+"&dat="+dat+"&tip="+kind.trim()+"&port="+port[0], // The server URL
                       function(data) {
                           //alert(data);
                           $("#nodes"+tableIndex).append(data);
                           $('#tableNodes'+tableIndex).dataTable({
                            "bPaginate": true,
                            "bLengthChange": false,
                            "bFilter": false,
                            "bSort": true,
                            "bInfo": true,
                            "bAutoWidth": true
                          });
                          tableIndex++;
                       }
            );
            $("#closeOverlay"+i).click(function() {
                //Find the box parent        
                //alert("click");
                var box = $(this).parents(".box").first();
                //Find the body and the footer
                var bf = box.find(".box-body, .box-footer");
                if (!box.hasClass("collapsed-box")) {
                    $(this).children(".fa-minus").removeClass("fa-minus").addClass("fa-plus");
                    box.addClass("collapsed-box");
                    bf.slideUp();
                } else {
                    box.removeClass("collapsed-box");
                    $(this).children(".fa-plus").removeClass("fa-plus").addClass("fa-minus");
                    bf.slideDown();
                }
                });
            }
            
            });
            
};