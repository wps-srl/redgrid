/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

$(document).ready(function(){

	$('#realTimeTable').DataTable();

                        
	change();
	setInterval(change,5000);
	
	changeMaps();
	setInterval(changeMaps,40000);
	
	readReal();
	setInterval(readReal,25000);

                        
                        
});


function readReal() {

    $(".valTable").each(function () {

        var id = $(this).attr("id");
        var arrayId = id.split("_");
        var panel = arrayId[0];
        var port = arrayId[1];
	
        $.ajax({
            url: "api/get_instant_data_with_time.php?id=" + panel + "&port=" + port,
            success:
				function (data){
					var dataArray=data.split("#");
					if(data.indexOf("DAQ")<0 && dataArray[0]!=="" && isFinite(dataArray[0])){
						$("#"+id).text(parseFloat(dataArray[0]).toFixed(2));
						/*var d = new Date(dataArray[1]);
						var dataString="";
						if (d.getDate()<10)
							dataString=dataString+"0"+d.getDate()+"/";
						else
						dataString=dataString+d.getDate()+"/";
						if (d.getMonth()<10)
							dataString=dataString+"0"+(d.getMonth()+1)+"/";
						else
							dataString=dataString+(d.getMonth()+1)+"/";
						dataString=dataString+d.getFullYear()+" ";
						if (d.getHours()<10)
							dataString=dataString+"0"+d.getHours()+":";
						else
							dataString=dataString+d.getHours()+":";
						if (d.getMinutes()<10)
							dataString=dataString+"0"+d.getMinutes()+":";
						else
							dataString=dataString+d.getMinutes()+":";
						if (d.getSeconds()<10)
							dataString=dataString+"0"+d.getSeconds();
						else
							dataString=dataString+d.getSeconds();*/
						$("#"+panel+"_"+port+"_timeTable").text(dataArray[1]);
					}else{
						$("#"+id).text("ND");
						$("#"+panel+"_"+port+"_timeTable").text("ND");
					}
				

              }
        });

   });


}

	
function change () {
	
		$.ajax({
		
			url:"server/query_home.php?fun=1",
			success: 
			
				function(response)
				{
					$("#spnConnectedNodes").text(response);
				}
		
			});
		
				
		$.ajax({			
			url:"server/query_home.php?fun=2",
			success: 
				
				function(response)
				{
					$("#spnConnectedGateways").text(response);
				}
		
		});
		
		
		$.ajax({			
			url:"server/query_home.php?fun=3",
			success: 
				
				function(response)
				{
					$("#spnSentData").text(response);
				}
		
		});
		
		
		$.ajax({
		
			url:"server/query_home.php?fun=4",
			success: 
				
				function(response)
				{
					$("#spnConnectedProbes").text(response);
				}
		
		});
		
		$.ajax({
		
			url:"server/query_home.php?fun=5",
			success: 
				
				function(response)
				{
				    $("#ulEvents").empty();
					$("#ulEvents").append(response);
				}
		
		});
		
		
		$.ajax({
		
			url:"server/query_home.php?fun=6",
			success: 
				
				function(response)
				{
				    $("#ulSystemState").empty();
					$("#ulSystemState").append(response);
				}
		
		});
		
}

		
function changeMaps (){
			
		$.ajax({			
			url:"server/update_chart.php?fun=1",
			success: 
				function(response)
				{
				 var dataArray = response.split(",");
				 var d2 = new Array();
				 for (i = 0; i < dataArray.length ; i++) {
              	         
                        	   	d2.push([i, parseFloat(dataArray[i])]);
				   
                             }

				$.plot("#divGraph", [d2], {
                        		xaxis: {mode: "categories"},
	                        series: {
                            lines: {
                                show: true
                            },
                            points: {
                                show: true
                            },
                            color: "#dd4b39"
                       	 },
	                        grid: {
       	                     hoverable: true,
              	              clickable: true
	                        }
       	             });

				 $("<div id='tooltip1'></div>").css({
                        position: "absolute",
                        display: "none",
                        border: "1px solid #fdd",
                        padding: "2px",
                        "background-color": "#fee",
                        opacity: 0.80
                    }).appendTo("body");

                    $("#divGraph").bind("plothover", function (event, pos, item) {


                        var str = "(" + pos.x.toFixed(2) + ", " + pos.y.toFixed(0) + ")";
                        $("#hoverdata").text(str);

                        if (item) {
                            var x = item.datapoint[0].toFixed(2),
                                    y = item.datapoint[1].toFixed(0);

                            $("#tooltip1").html(y)
                                    .css({top: item.pageY + 5, left: item.pageX + 5})
                                    .fadeIn(200);
                        } else {
                            $("#tooltip1").hide();
                        }

                    });
			}
					
		
		});
			
		$.ajax({
		
			url:"server/update_map.php?fun=1",
			success: 
				
				function(nodes)
				{
					if (!nodes.length || !window.google)
						return;

					mymap = new google.maps.Map(document.getElementById("map"), {
						zoom: 6,
						center: new google.maps.LatLng(nodes[0].lat, nodes[0].lng),
						mapTypeId: google.maps.MapTypeId.ROADMAP
					});

					$.each(nodes, function (i, node) {
						new google.maps.Marker({position: new google.maps.LatLng(node.lat, node.lng), map: mymap, title: node.name});
					});
				}
		});
}

// shows the details of the event clicked in events.php
function changeDetails2 (id,data) 
{
	window.location.href = 'events.php?id='+id+'&data='+data;	
}
	
	
