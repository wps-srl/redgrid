/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
var kind = "";
var portstart = getUrlParameter('port');
var idstart = getUrlParameter('id');
var intervalId;
generatedStream=0;
var closePort;
var closeAddress;
var userNameClose;
var passwordClose;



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
			url:"server/query_probe_details.php?fun=8&id="+idstart+"&address="+closeAddress+"&port_name="+closePort+"&userName="+userNameClose+"&password="+passwordClose,
			success: 
					
				function(response)
				{
					//alert('Goodbye!');
				}
			});
		
		}
		
		
	}
     
        generaStreaming();
		
		
		$("#btnPlayStreaming").click(function()
		{
			//alert(idstart);
			generatedStream=1;
			
			$.ajax({			
			url:"server/query_probe_details.php?fun=6&id="+idstart,
			success: 
					
				function(response)
				{
						//if there is no error
						if(response.indexOf("failure")==-1)
						{	
							//alert(response);
							//var testValue="http://video.example.org:30051";
							$("#divStreaming").empty();
							
							$("#divStreaming").append('<center><img id="imgLoadStreaming" style="-webkit-user-select: none;" src="./img/loading.svg"></center>');
							
							$("#divStreaming").append('<img id="imgStreaming" style="-webkit-user-select: none; width:100%; display:none" src="'+response+'">');
							
							//intervalId=setInterval(statusStreaming,5000);
							
							temp=response.split(":");
							var addressS=temp[0];
							var portS=temp[1];
							var userNameS=temp[2];
							var passwordS=temp[3];
							
							closeAddress=addressS;
							closePort=portS;
							userNameClose=userNameS;
							passwordClose=passwordS;

							//alert("call: "+portS+" "+addressS);
						
						
							var intervalId=setInterval(function() {statusStreaming(addressS,portS,intervalId,idstart,userNameS,passwordS)},5000);
							$("#pError").hide();
												
							// while the streaming loads a loading gif is shown
							// check via ajax every 5 seconds whether the action row that opens the stream was deleted
							// once deleted, hide the loading gif and show the stream as done now
						}
						else
						{
							$("#pError").show();
							
						}
				}
				
			});
			
        });
		
		
		// var nodeId = $("#nodeIdCompOverlay").val();
		//alert(portstart); 
    
        $.post(
                      //"server/query_probe_details.php?fun=3&id="+idstart, // The server URL
					  "server/query_node_details.php?fun=3&id="+idstart, // The server URL
                       function(data) {
						   
                           var dataArray = data.split(",");
                           $("#nodeIdCompOverlay").val(idstart);
                           $("#nameCompOverlay").val(dataArray[0]);
                           $("#latitudeCompOverlay").val(dataArray[1]);
                           $("#longitudeCompOverlay").val(dataArray[2]);
                           $("#addressCompOverlay").val(dataArray[3]);
                           $("#frequencyCompOverlay").val(dataArray[4]);
						   $("#kindCompOverlay").val(dataArray[5]);
                           
						   /*
						    var dataArray = data.split(",");
                           $("#codeCompOverlay").val(idstart);
                           $("#nodeIdCompOverlay").val(dataArray[0]);
                           $("#portCompOverlay").val(dataArray[1]);
                           $("#kindCompOverlay").val(dataArray[2]);
                           $("#nameCompOverlay").val(dataArray[3]);
                           $("#parametersCompOverlay").val(dataArray[4]);
                           refresh_div();
						   */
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
                      "server/ReportCSV.php?fun=1&id="+id+"&data="+dat+"&kind="+kind.trim()+"&data2="+dat2, // The server URL
                       function(data) {
                           alert(data);
                       } 
            );
        });
        
 
        
    });
	
	

	function statusStreaming(address,port_name,intervalId,id,userNameS,passwordValue)
	{
		

		//alert(address);
		//alert(port_name);
		
		
		$.ajax({			
			url:"server/query_probe_details.php?fun=7&address="+address+"&port_name="+port_name+"&id="+id+"&userName="+userNameS+"&password="+passwordValue,
			success: 
					
				function(response)
				{
					//alert(response);
					if(response.indexOf("connected")>-1)
					{
						//alert("hide");
						$("#imgLoadStreaming").hide();		
						clearInterval(intervalId);
						$("#imgStreaming").show();
					}
				
				}
				
			});
	}
	
	
	function generaStreaming()
	{
		
	  var userKind= $("#param").text();
	  
	  if(userKind=="system" || userKind=="administrator")
	  {
		  //$("#divStreaming").append('<img style="-webkit-user-select: none; width:100%;" src="http://video.example.org:30051/">');
		  $("#divStreaming").append('<center><button type="button" id="btnPlayStreaming" class="btn-lg btn-info" style="margin-top:130px;"><i class="fa fa-toggle-right"></i></button></center>');
		  $("#divStreaming").append("<br><center><p id='pError' style='display:none;'>An error occurred while loading the streaming</p><center>");
		  
	  }
	  else
	  {
		  
		  $("#divStreaming").append('<center><h3>You do not have permission to view the video streaming</h3></center>');
		  
	  }
	
	}
	
    
 