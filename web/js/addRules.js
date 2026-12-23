/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
var globalRow=1;
var globalElementRow=0;
var globalElementSecond=0;
var rowCounter=1;

var nodesDivContent= new Array('0','0','0','0','0','0','0','0','0','0','0');
var operatorDivContent= new Array('0','0','0','0','0','0','0','0','0','0','0');
var operatorDivContentVal= new Array('0','0','0','0','0','0','0','0','0','0','0');

var ActuatorNodesDiv="0";
var ActuatorOperationsDiv="=";
var ActuatorOperationsValDiv="eq";
var actuatorId="0";
var commandId=0;

var userRuleStringDb='';

// id of the node/actuator to show in the list of droppable items
var nodeIdDrop=" ";
var actuatorIdDrop=" ";

var listNodeIds= new Array();
var listNodeNames= new Array();
var listNodeKinds= new Array();

$(document).ready( 
	
	function()
	{
			
			
			$('#toggleAlarm').bootstrapToggle();

			
			// makes the elements draggable and binds an event to the button
			init();

			//initialize the page content when editing a command
			initialize();
						
			var string = $("#param2").text();
			var temp= string.split("#");
			var kind= temp[0];
			var nodeId=temp[1];
			
			// creates the list of actuators and nodes and makes them droppable
			listActuatorsAndNodes(nodeId,kind);
			
			//creates the operator list and makes the items droppable
			listFunctions(kind);
			
			
			 $("#weekCal").weekLine({
				mousedownSel: false,
				onChange: function () {
                    $("#selectedDays").html(
                           $(this).weekLine('getSelected')
                    );
            }
           });
           
           /*DISABLE THE FOLLOWING FIELDS WHEN THE PAGE STARTS*/
           $('#weekCal').css("pointer-events", "none");
		   
		   //condition list row
           $('#divRow1').css("opacity", "0.3");

		    //actuation row
           $('#divRowAct').css("opacity", "0.3");
           
           /*ON/OFF BUTTON ALARM*/
           $(function() {
            $('#toggleAlarm').change(function() {
              if($(this).prop('checked')){
                  /*If the toggle button is ON the form is enabled*/
                  $('#sendUsers').prop('disabled', false);
				  $('#btnOverlayEmail').prop('disabled', false);
				  $('#alarmTextField').prop('disabled', false);
				  $('#alarmClearedTextField').prop('disabled', false);
              }else{
                  /*If the toggle button is OFF the form is disabled*/
                  $('#sendUsers').prop('disabled', true);
				  $('#alarmTextField').prop('disabled', true);
				  $('#alarmClearedTextField').prop('disabled', true);
				  $('#btnOverlayEmail').prop('disabled', true);
				  
              }
            });
          });
          
          /*ON/OFF BUTTON VALIDITY*/
          $(function() {
            $('#toogleValidity').change(function() {
              if($(this).prop('checked')){
                  /*If the toggle button is ON the form is enabled*/
                  $('#startHour').prop('disabled', false);
                  $('#endHour').prop('disabled', false);
                  $('#weekCal').css("pointer-events", "auto");
              }else{
                  /*If the toggle button is OFF the form is disabled*/
                  $('#startHour').prop('disabled', true);
                  $('#endHour').prop('disabled', true);
                  $('#weekCal').css("pointer-events", "none");
              }
            });
            
            
          });
          
		  
          /*CONDITION LIST ON/OFF BUTTON*/
          $(function()
		  {
            $('#toogleList').change(function()
			{
              if($(this).prop('checked'))
			  {
				  $('#divRow1').css("opacity", "1");
				  for(var t=1;t<=8;t++)
				  {
					    var l=t+1;
						if((nodesDivContent[t]!='0') && (operatorDivContent[t]!='0'))
						{
							$('#divRow'+t).css("opacity", "1");
							$('#divRow'+l).css("opacity", "1");
						}
				  }

				  $('#divMan').css("opacity","1");
              }
			  else
			  {
                  for(var p=1;p<=9;p++)
				  {
					    $('#divRow'+p).css("opacity", "0.3");
				  }

				  $('#divMan').css("opacity", "0.3");
              }
            });
          });
		  
          
          /*ON/OFF BUTTON ACTION*/
          $(function() {
            $('#toogleAction').change(function() {
              if($(this).prop('checked')){
                  /*If the toggle button is ON the form is enabled*/
                  $('#divRowAct').css("opacity", "1");
				  $('#divManAtt').css("opacity", "1");
              }else{
                  /*If the toggle button is OFF the form is disabled*/
                  $('#divRowAct').css("opacity", "0.3");
				  $('#divManAtt').css("opacity", "0.3");
              }
            });
          });
              


		/*Opens the overlay to select e-mail addresses*/
		$("#btnOverlayEmail").click(function () 
		{
			
			$.ajax({			
					url:"server/query_addRules.php?fun=8",
					success: 
					
					function(response)
					{
						
						$('#divTable').empty();
						$('#divTable').append(response);
						   
					   $(function () 
					   {
							 $('#usersTable').dataTable(
							 {
							  "bPaginate": true,
							  "bLengthChange": true,
							  "bFilter": true,
							  "bSort": true,
							  "bInfo": true,
							  "bAutoWidth": true

							  });
						  });
						
							
					
					    $('#overlay').fadeIn('fast');
		            	$('#box').fadeIn('slow');
						
					}
					
			});
			
			
		});
		
		
		//insert button in the overlay
		$("#btnInsertEmail").click(
				
			function () 
			{
				
			
			  var string="";
			  var firstItem=1;
			  
			  $("#usersTable>tbody>tr").each(function()
			   {

					var check = $(this).find(":nth-child(4)").find(":nth-child(1)");  
					var email = $(this).find(":nth-child(3)"); 
					  
					   
					if ($(check).is(":checked"))
					{
						
						if(firstItem)
						{
							string=$(email).text();
							firstItem=0;
						}
						else
						{
							string=string+","+$(email).text();
						}
					}
					
				

				});
				
				// insert the selected e-mails if not already present
				if(string!="")
				{
					var content=$("#sendUsers").val();
					
					if(content!="")
					{
						temp=string.split(",");
						num=temp.length;
						for(var i=0;i<num;i++)
						{
													//if not contained
							if (content.indexOf(temp[i]) == -1)
							{
								content=$("#sendUsers").val();
								$("#sendUsers").val(content+','+temp[i]);
							}
							
						}
						
						
					}
					else
						$("#sendUsers").val(string);
				}
				
				
				$('#overlay').fadeOut('fast');
				$('#box').hide();
				
						
			}
		);
		
		
		//close from the overlay X
		$(".closeOverlay").click(
				function () {

					$('#overlay').fadeOut('fast');
					$('#box').hide();
		});
		
		//emergency overlay close
		$("#overlay").click(
				function () 
				{
					$(this).fadeOut('fast');
					$('#box').hide();
					$('#overlay').hide();
		});


			  
    });
		



function init() 
{


	//$(".small-box bg-aqua-gradient").addClass("small-box bg-yellow-gradient");	
	
	ableRow();
	
	// if the create command button is pressed
	$('#btnSendCommand').click(
		function()
		{
			createString();
			var action='';
			//alert($('#editTitle').text());
			
			
			if($('#editTitle').text()=='Edit command')
			{
				action='edit';

			}
			else
			{
				action='insert';

			}
			
			
			createStringDatabase(action);
		});

		
		
	
	 $('#divOperator9').droppable( 
	  {
				//hoverClass: 'hovered',
				accept :  
										function ( d )  
										{  
											if ( d . hasClass ( "actuatorOperator" ) && $('#toogleAction').prop('checked')) 
											{  
												return  true ; 
											} 
										}, 
				
				drop: handleDropEvent112
				
      } );
	 
	  $('#divElement1Row9').droppable( 
	  {
				//hoverClass: 'hovered',
				accept :  
										function ( d )  
										{  
											if ( d . hasClass ( "nodeActuator" ) && $('#toogleAction').prop('checked')) 
											{  
												return  true ; 
											} 
										}, 
				
				drop: handleDropEvent11
				
      } );
	  
	  
	  

}

// enables the rows  
function ableRow()
{			  
			//makes the node containers droppable
			$('#closing'+(globalRow-1)).show();
			
			 $('#divElement1Row'+globalRow).droppable( 
			{
				//hoverClass: 'hovered',
				accept :  
					function ( d )  
					{  
						if ( d . hasClass ( "simpleNodes" ) && $('#toogleList').prop('checked'))
						{  
							return  true ; 
						} 
						else
						{
							
							if ( d . hasClass ( "nodeActuator" ) && $('#toogleList').prop('checked'))
							{  
								return  true ; 
							}
							
						}
				
					}, 
					
				drop: handleDropEvent
				
    		} );
			  
			
			$('#divOperator'+globalRow).droppable( 
			{
				//hoverClass: 'hovered',
				accept :  
										function ( d )  
										{  
											if ( d . hasClass ( "operators" ))
											{  
												return  true ; 
											} 
										}, 
				
				drop: handleDropEvent2
				
			} );
}


			// function called on drop of ...
     	function handleDropEvent( event, ui ) 
		{
			
			  var draggable = ui.draggable;
			  if(draggable . hasClass ( "nodeActuator" ))
			  {
				  
					$('#divElement1Row'+globalRow).addClass('small-box bg-red-gradient');
			  }
			  
			  //alert( 'The square with ID "' + draggable.attr('name') + '" was dropped onto me!' );
			  var text='<center><h4 style="color:black;">Name: &nbsp;'+draggable.attr('name')+'</h4></center>';
			  
	  
			  nodesDivContent[globalRow]=draggable.attr('name');
			 // alert(nodesDivContent[globalRow]);
			  
			  $('#divElement1Row'+globalRow).empty();
			  $('#divElement1Row'+globalRow).append(text);

			  id=draggable.attr('id');
			  id=id.replace("divNode"," ");
			  id=id.replace("divActuator"," ");
			  $('#divElement1Row'+globalRow).attr('name',id);
			  
			  temp=id.split("-");
			 
			 
			  nodeIdDrop=temp[0];
			  nodeIdDrop=nodeIdDrop.replace(" ","");
			 
			 
			  actuatorIdDrop=nodeIdDrop;

			  //listActuatorsAndNodes(nodeIdDrop,actuatorIdDrop);
		     
			
			  globalElementRow=1;
			  if(globalElementSecond==1)
				 divOpacity();
		  
		}

		function handleDropEvent2( event, ui ) 
		{
			
		  var draggable2 = ui.draggable;
		   var parts=draggable2.attr('name').split("-");
		  //alert( 'The square with ID "' + draggable.attr('name') + '" was dropped onto me!' );
		  var text2='<center><h4 style="color:black;">'+parts[0]+'</h4></center>';
		  
		  operatorDivContent[globalRow]=parts[0];
		  operatorDivContentVal[globalRow]=parts[1];
		  
		  $('#divOperator'+globalRow).empty();
		  $('#divOperator'+globalRow).append(text2);
		  
		  
		  
		  globalElementSecond=1;
		   if(globalElementRow==1)
			 divOpacity();
		}
		
		 // function called when an element is dropped on the actuator row
		function handleDropEvent11( event, ui ) 
		{
			  var draggable = ui.draggable;
			  
			  
			  //alert( 'The square with ID "' + draggable.attr('name') + '" was dropped onto me!' );
			  var text='<center><h4 style="color:black;">Name: &nbsp;'+draggable.attr('name')+'</h4></center>';
				
			  ActuatorNodesDiv=draggable.attr('name');
			  
			  //get the id of the dropped actuator
			  actuatorId=draggable.attr('id');
			  actuatorId=actuatorId.replace("divActuator"," ");
			  $('#divElement1Row9').attr('name',actuatorId);
			  
	
			  $('#divElement1Row9').empty();
			  $('#divElement1Row9').append(text);
			  
			  temp=actuatorId.split("-");
			  
			 
			  actuatorIdDrop=temp[0];

			  actuatorIdDrop=actuatorIdDrop.replace(" ","");
			  nodeIdDrop=actuatorIdDrop;
			 
			  
			  //listActuatorsAndNodes(nodeIdDrop,actuatorIdDrop);

		}
		
		
		function handleDropEvent112( event, ui ) 
		{
			  var draggable = ui.draggable;
			  
			  //alert( 'The square with ID "' + draggable.attr('name') + '" was dropped onto me!' );
			  var parts=draggable.attr('name').split("-");
			  //var text='<center><h4 style="color:black;">'+draggable.attr('name')+'</h4></center>';
				var text='<center><h4 style="color:black;">'+parts[0]+'</h4></center>';
			  //ActuatorOperationsDiv=draggable.attr('name');
			  ActuatorOperationsDiv=parts[0];
			  ActuatorOperationsValDiv=parts[1];
				
			  $('#divOperator9').empty();
			  $('#divOperator9').append(text);

		}
		
		// function called when an element is dropped on the actuator row
		function handleDropEvent22( event, ui ) 
		{
		  var draggable2 = ui.draggable;
		  
		   var parts=draggable.attr('name').split("-");
		   //var text2='<center><h4 style="color:black;">'+draggable2.attr('name')+'</h4></center>';
		  var text='<center><h4 style="color:black;">'+parts[0]+'</h4></center>';
		
		  ActuatorOperationsDiv=parts[0];
		   ActuatorOperationsValDiv=parts[1];

		  $('#divOperator9').empty();
		  $('#divOperator9').append(text2);
		  
		
		  //alert(NodeOperationsDiv);
		
			
		 
		}
		

		
function divOpacity()
{

			//Enables the row (not transparent)
			
			rowCounter=rowCounter+1;
			globalRow=globalRow+1;
			//alert(rowCounter);
			globalElementSecond=0;
			globalElementRow=0;
			
			
			
			//if('#divElement1Row1' === 1 && '#divOperator1' === 1){
            $('#divRow'+globalRow).fadeTo(1000, 1, function() {
                //alert('Complete');
                 });
			
			//enables the row	 
            ableRow();
			//}
};


		
$(document).ready( 
	
		function()
		{
			
			setInterval(createString,2000);
				
			//setInterval(listActuatorsAndNodes(nodeIdDrop,actuatorIdDrop),5000);
			//setInterval(changeTable (data,data2,typeSearch),5000);
			
		
		});

function createString()
{
	userRuleString="";
	userRuleStringDb="";
	
	if($('#toogleValidity').prop('checked'))
	{
		var startHour= $('#startHour').val();
        var endHour= $('#endHour').val();
		var days =  $("#weekCal").weekLine('getSelected', 'indexes'); 
		
		/*replace numbers 0 to 6 with the days of the week so that they can be saved in the 
        * DB stores Sun, Mon etc. and not 1, 2, etc.*/
       
	   userRuleStringDb= userRuleStringDb+'<b>From</b> '+startHour+' <b>to</b> '+endHour+' <b>on:</b> '+days+' ';
	   //alert(userRuleStringDb);
	   
		days = days.replace("0", "Sun");
        days = days.replace("1", "Mon");
        days = days.replace("2", "Tue");
        days = days.replace("3", "Wed");
        days = days.replace("4", "Thu");
        days = days.replace("5", "Fri");
        days = days.replace("6", "Sat");
		
		
		//var num=days.length();
		//alert(days);
		
		var userRuleString= '<h3><b>From</b> '+startHour+' <b>to</b> '+endHour+' <b>on:</b> '+days+' </h3>';
		//alert(testString);
	   

	}	
		
		
		userRuleString+='<h3><b>If:</b> ';
		userRuleStringDb+='<b>If:</b> ';

		var operator;
		
		operator= operatorDivContentVal[1];

			//first command
			if((nodesDivContent[1]!='0') && (operatorDivContent[1]!='0'))
			{
				
				userRuleString=userRuleString+ nodesDivContent[1]+' '+operatorDivContent[1]+' '+$('#input'+1).val();
				
				userRuleStringDb+= nodesDivContent[1]+' '+operator+' '+$('#input'+1).val();
				
				
			}
		
		
		
			
			for(i=2;i<=globalRow;i++)
			{
				operator= operatorDivContentVal[i];
			
				
				
				if((nodesDivContent[i]!='0') && (operatorDivContent[i]!='0'))
				{
					
					
					
					userRuleString=userRuleString+ '<b> and </b>'+nodesDivContent[i]+' '+operatorDivContent[i]+' '+$('#input'+i).val();
					
					userRuleStringDb+='<b> and </b>'+nodesDivContent[i]+' '+operator+' '+$('#input'+i).val();
					
				}
			}
	//}
	
	
	if($('#toogleAction').prop('checked'))
	{

		if((ActuatorNodesDiv!='0') && (ActuatorOperationsDiv!='0'))
		{
			operator= ActuatorOperationsValDiv;


			userRuleString=userRuleString+'<b> then:</b> '+ActuatorNodesDiv+' '+ActuatorOperationsDiv+' '+$('#input9').val();
			
			userRuleStringDb+='<b> then:</b> '+ActuatorNodesDiv+' '+operator+' '+$('#input9').val();
		}
	
	}
	
	if($('#toggleAlarm').prop('checked'))
	{
		userRuleString=userRuleString+'<b>  ALARM</b>( '+$('#sendUsers').val()+')';
		userRuleStringDb=userRuleStringDb+'<b>  ALARM </b>( '+$('#sendUsers').val()+')';
	}
	

	userRuleString=userRuleString+'</h3>';
	

	
	
	$('#commandString').empty();
	$('#commandString').append('<p>'+userRuleString+'</p>');
	//alert(userRuleStringDb);
	
}	




// builds the string representing the command and saves it to the database in a suitable format
function createStringDatabase(action)
{
	
	
	var resultString='';

	var commandFilled=0;
	var actuationFilled=0;
	var nameFilled=0;
	var name=$('#commandInput').val();
	var operator;
	
	
	if($('#toogleValidity').prop('checked'))
	{
		var startHour= $('#startHour').val();
        var endHour= $('#endHour').val();
		var days =  $("#weekCal").weekLine('getSelected', 'indexes'); 
		
		
		//alert("user: "+userRuleStringDb);
		
		resultString=resultString+'t_'+startHour+'_'+endHour+'__'+days+'';
		
	   
	    //alert(resultString);

	}	
	
	
	if(name!=0)
	{
		
			var nameFilled=1;
		
	}
	
	operator= operatorDivContentVal[1];		

	if((nodesDivContent[1]!='0') && (operatorDivContent[1]!='0') && $('#toogleList').prop('checked'))
	{
				//if($('#toogleValidity').prop('checked'))
				//{
						resultString=resultString+'*c_';
						//alert("here");
				//}
				//else
				//{
						//resultString=resultString+'c_';
				//}
					
				//resultString=resultString + nodesDivContent[1]+':'+operator+':'+$('#input'+1).val();
				resultString=resultString + $('#divElement1Row'+1).attr('name')+':'+operator+':'+$('#input'+1).val();
				
				var commandFilled=1;
	
	}
	
	
	for(i=2;i<globalRow;i++)
	{
		
			var operator;
			operator= operatorDivContentVal[i];
	
			if((nodesDivContent[i]!='0') && (operatorDivContent[i]!='0') && $('#toogleList').prop('checked'))
			{
				
				//resultString=resultString + '%'+nodesDivContent[i]+':'+operator+':'+$('#input'+i).val();
				resultString=resultString + '%'+$('#divElement1Row'+i).attr('name')+':'+operator+':'+$('#input'+i).val();
				
				var commandFilled=1;
	
			}
			
		
	}
	operator= ActuatorOperationsValDiv;


	var holdActuation=0;
	if((ActuatorNodesDiv!='0') && (ActuatorOperationsDiv!='0')  && $('#toogleAction').prop('checked'))
	{

		//resultString=resultString+'='+ActuatorNodesDiv+':'+operator+':'+$('#input9').val();
		resultString+='*a_';
		resultString=resultString+actuatorId+':'+operator+':'+$('#input9').val();
		var actuationFilled=1;
		var holdActuation= $('#inputManAtt').val();
	}
	
	

	if($('#sendUsers').val()!="" && $('#alarmTextField').val()!=""  && $('#alarmClearedTextField').val()!=""  && $('#toggleAlarm').prop('checked'))
	{
		var mailList=$('#sendUsers').val();
		var tempMail= mailList.split(",");
		var numMail= tempMail.length;
		actuationFilled=1;
		
		var mailOk=1;
		
		for(var k=0;k<numMail;k++)
		{
			if(CheckMail(tempMail[k])=="no")
			{
				alert("The email address entered: ''"+tempMail[k]+"'' is not in the correct format");
			    mailOk=0;
			}
			//	alert("mailOk "+mailOk);
		}
		
		//alert("mailOk "+mailOk);
		
		if( mailOk==1)
			resultString+='*w_'+$('#sendUsers').val();
	}
	

	
	if(commandFilled!=0 && actuationFilled!=0 && nameFilled!=0 &&  mailOk!=0)
	{
		
		//alert("ok");
		var kind='addAction';
	
		var alarm=$('#alarmTextField').val();
		var alarmCleared=$('#alarmClearedTextField').val();
		var hold= $('#inputMan').val();
		//var holdActuation= $('#inputManAtt').val();
		
		//alert(hold);
		//alert(holdActuation);
		
		if(action=='insert')
		{
			
				var string = $("#param2").text();
				var temp= string.split("#");
				//var kind2= temp[0];
				var idDest=temp[1];
				//alert(idDest);
		
				//insert rule
				$.ajax({			
					url:"server/query_addRules.php?fun=3&id="+actuatorId+"&type="+kind+"&str="+resultString+"&strUser="+userRuleStringDb+"&name="+name+"&alarm="+alarm+"&alarmCleared="+alarmCleared+"&hold="+hold+"&holdActuation="+holdActuation+"&idDest="+idDest,
					success: 
					
					function(response)
					{
						//alert('hello'+actuatorId);
						setTimeout('window.location.href="rules.php"', 0);
						alert('Rule successfully stored in the database');
						
					}
					
				});
				
				//alert('insert succeeded');
		}
		else
		{
			
			var string = $("#param2").text();
			var temp= string.split("#");
			//var kind2= temp[0];
			var idDest=temp[1];
			
			// edit rule
			$.ajax({			
					url:"server/query_rules.php?fun=3&nodeId="+actuatorId+"&id="+commandId+"&type="+kind+"&str="+resultString+"&strUser="+userRuleStringDb+"&name="+name+"&alarm="+alarm+"&alarmCleared="+alarmCleared+"&hold="+hold+"&holdActuation="+holdActuation+"&idDest="+idDest,
					success: 
					
					function(response)
					{
						//alert(resultString);
						setTimeout('window.location.href="rules.php"', 0);
						alert('Rule successfully edited');
						
					}
					
				});
			
		}
		
	}
	else
	{
		
		if(commandFilled==0)
		{
			alert('at least one command must be provided');
		}
		else
		{
			if(actuationFilled==0)
			{		
				alert('the actuation or alarm row must be filled in');
			}
			else if(nameFilled==0)
			{
				alert('the command name must be provided');
			}
	
		}
	}
	
}	

function CheckMail(mail) 
{ 
   var EmailAddr = mail; 
   var Filter = /^([a-zA-Z0-9_.-])+@(([a-zA-Z0-9-]{2,})+.)+([a-zA-Z0-9]{2,})+$/; 
   if (Filter.test(EmailAddr)) 
		return "si"; 
   else 
		return "no"; 

}


function testValue(rowNumber)
{
			// remove the class that turns the element red
			$('#divElement1Row'+rowNumber).removeClass('bg-red-gradient');
			//$('#divElement1Row'+rowNumber).addClass('small-box bg-aqua-gradient');

			
			//delete the selected row
			$('#divElement1Row'+rowNumber).empty();
			$('#divOperator'+rowNumber).empty();
	
			// initialize it with the default value
			$('#divElement1Row'+rowNumber).append('<center><h4> Node name </h4></center>');
			$('#divOperator'+rowNumber).append('<center><h4> operator </h4></center>');
			//initialize the numeric field to 0
			$('#divElement3Row'+rowNumber).replaceWith('<div id="divElement3Row'+rowNumber+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+rowNumber+'" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
			
		

			// remove it from the array
			nodesDivContent[rowNumber]='0';
			operatorDivContent[rowNumber]='0';
			
			//hide the closing x
			$('#closing'+rowNumber).hide();

			
			// handles the case where all 8 rows are filled
			var lastRow=0;

			
			//alert('count rows:'+rowCounter);
			for(i=1;i <= rowCounter;i++)
			{
				//alert('loop'+i);
				y=i+1;
				// if the next row is filled
				if(nodesDivContent[y]!=0)
				{
					if(nodesDivContent[i]==0)
					{
					
							//alert('swapping the content of rows'+i+','+y)
							// swap the content of the 2 rows
							
							var tempElem=nodesDivContent[i];
							var tempOp=operatorDivContent[i];
							var tempVal=$('#input'+i).val();
							//alert(tempVal);
							
							var tempElem2=nodesDivContent[y];
							var tempOp2=operatorDivContent[y];
							var tempVal2=$('#input'+y).val();
							//alert(tempVal2);
						
							//clear the current row and put the next one in it
							$('#divElement1Row'+i).empty();
							$('#divOperator'+i).empty();
							$('#divElement1Row'+i).append('<center><h4 style="color:black;"> name:&nbsp;'+tempElem2+'</h4></center>');
							$('#divOperator'+i).append('<center><h4 style="color:black;">'+tempOp2+'</h4></center>');
							$('#input'+i).val(tempVal2);
							$('#closing'+i).show();
							
							//clear the next one, and if the previous content is !=0 copy it there
							$('#divElement1Row'+y).empty();
							$('#divOperator'+y).empty();
							
							if(nodesDivContent[i]==0)
							{
							
								$('#divElement1Row'+y).append('<center><h4> Node name </h4></center>');
								$('#divOperator'+y).append('<center><h4> operator </h4></center>');
								$('#closing'+y).hide();
								$('#divElement3Row'+y).replaceWith('<div id="divElement3Row'+y+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+y+'" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
								
							}
							else
							{
								$('#divElement1Row'+y).append('<center><h4 style="color:black;"> name:&nbsp;'+tempElem+'</h4></center>');
								$('#divOperator'+y).append('<center><h4 style="color:black;">'+tempOp+'</h4></center>');
								$('#closing'+y).show();
								$('#divElement3Row'+y).replaceWith('<div id="divElement3Row'+y+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+y+'" type="text" class="knob" value="'+tempVal+'" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
								
							}
							//startKnob();
							
							// change the values in the global variables
							nodesDivContent[i]=tempElem2;
							operatorDivContent[i]=tempOp2;
							
							nodesDivContent[y]=tempElem;
							operatorDivContent[y]=tempOp;
							
							
							// swap the colors
							if($('#divElement1Row'+i).hasClass( "bg-red-gradient" ))
							{
										$('#divElement1Row'+i).removeClass('bg-red-gradient');
										$('#divElement1Row'+y).addClass('bg-red-gradient');
							}
							else
							{
								
								if($('#divElement1Row'+y).hasClass( "bg-red-gradient" ))
								{
										$('#divElement1Row'+i).addClass('bg-red-gradient');
										$('#divElement1Row'+y).removeClass('bg-red-gradient');
								}
								
							}
							
					}
				}
				
				else
				{
					k=y+1;
					// the next one is =0, and so is the one after
					if(nodesDivContent[k]==0)
					{
						//alert('next=0 and also the one after');
						if(rowCounter>8)
						{
							//alert('last row: set the number of rows to 8');
							$('#divElement1Row'+8).empty();
							$('#divOperator'+8).empty();
							$('#divElement1Row'+8).append('<center><h4> Node name </h4></center>');
							$('#divOperator'+8).append('<center><h4> operator </h4></center>');
							$('#divElement3Row'+y).replaceWith('<div id="divElement3Row'+8+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+8+'" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
							startKnob();
							$('#closing'+8).hide();
							nodesDivContent[8]='0';
							operatorDivContent[8]='0';
							rowCounter=8;
							globalRow=8;
							lastRow=1;
						}
						break;
					}
					else
					{
						// the next one is =0 but the one after is not
						// swap the next one with the one after
						//alert('next=0 but not the one after, swapping them'+y+','+k)
						// swap the content of the 2 rows
						
						var tempElem=nodesDivContent[y];
						var tempOp=operatorDivContent[y];     
						var tempVal=$('#input'+y).val();
						
						var tempElem2=nodesDivContent[k];
						var tempOp2=operatorDivContent[k];
						var tempVal2=$('#input'+k).val();
						//alert(k+'   '+tempVal2);
					
						//clear the current row and put the next one in it
						$('#divElement1Row'+y).empty();
						$('#divOperator'+y).empty();
						$('#divElement1Row'+y).append('<center><h4 style="color:black;"> name:&nbsp;'+tempElem2+'</h4></center>');
						$('#divOperator'+y).append('<center><h4 style="color:black;">'+tempOp2+'</h4></center>');
						//$('#divElement3Row'+y).val(tempVal2);
						$('#divElement3Row'+y).replaceWith('<div id="divElement3Row'+y+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+y+'" type="text" class="knob" value="'+tempVal2+'" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
						$('#closing'+y).show();
						
						//clear the next one
						$('#divElement1Row'+k).empty();
						$('#divOperator'+k).empty();
						$('#divElement1Row'+k).append('<center><h4> Node name </h4></center>');
						$('#divOperator'+k).append('<center><h4> operator </h4></center>');
						//$('#divElement3Row'+k).val(tempVal);
						$('#divElement3Row'+k).replaceWith('<div id="divElement3Row'+k+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+k+'" type="text" class="knob" value="0" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
						$('#closing'+k).hide();
						
						nodesDivContent[y]=tempElem2;
						operatorDivContent[y]=tempOp2;
						
						nodesDivContent[k]=tempElem;
						operatorDivContent[k]=tempOp;
						
						// swap the colors
						if($('#divElement1Row'+y).hasClass( "bg-red-gradient" ))
						{
									$('#divElement1Row'+y).removeClass('bg-red-gradient');
									$('#divElement1Row'+k).addClass('bg-red-gradient');
						}
						else
						{
							
							if($('#divElement1Row'+k).hasClass( "bg-red-gradient" ))
							{
								    $('#divElement1Row'+y).addClass('bg-red-gradient');
									$('#divElement1Row'+k).removeClass('bg-red-gradient');
							}
							
						}
					
						
					}
				}
				
				
			}
			if(lastRow==0)
			{
				
				//alert('deleting the last row')
				$('#divRow'+rowCounter).fadeTo(1000, 0.3);
				$('#closing'+ rowCounter).hide();
				rowCounter=rowCounter-1;
				globalRow=globalRow-1;
				
			}
			//lastRow=1;
			startKnob();
		
}	

//updates the state of inputs with class knob
function startKnob() 
{
        /* jQueryKnob */

        $(".knob").knob({
          /*change : function (value) {
           //console.log("change : " + value);
           },
           release : function (value) {
           console.log("release : " + value);
           },
           cancel : function () {
           console.log("cancel : " + this.value);
           },*/
          draw: function () {

            // "tron" case
            if (this.$.data('skin') == 'tron') {

              var a = this.angle(this.cv)  // Angle
                      , sa = this.startAngle          // Previous start angle
                      , sat = this.startAngle         // Start angle
                      , ea                            // Previous end angle
                      , eat = sat + a                 // End angle
                      , r = true;

              this.g.lineWidth = this.lineWidth;

              this.o.cursor
                      && (sat = eat - 0.3)
                      && (eat = eat + 0.3);

              if (this.o.displayPrevious) {
                ea = this.startAngle + this.angle(this.value);
                this.o.cursor
                        && (sa = ea - 0.3)
                        && (ea = ea + 0.3);
                this.g.beginPath();
                this.g.strokeStyle = this.previousColor;
                this.g.arc(this.xy, this.xy, this.radius - this.lineWidth, sa, ea, false);
                this.g.stroke();
              }

              this.g.beginPath();
              this.g.strokeStyle = r ? this.o.fgColor : this.fgColor;
              this.g.arc(this.xy, this.xy, this.radius - this.lineWidth, sat, eat, false);
              this.g.stroke();

              this.g.lineWidth = 2;
              this.g.beginPath();
              this.g.strokeStyle = this.o.fgColor;
              this.g.arc(this.xy, this.xy, this.radius - this.lineWidth + 1 + this.lineWidth * 2 / 3, 0, 2 * Math.PI, false);
              this.g.stroke();

              return false;
            }
          }
        });  /* END JQUERY KNOB */
}


//initialize the page content with the information about the command to edit
function initialize() 
{

	$.ajax({			
		url:"server/query_addRules.php?fun=6",
		success: 
					
		function(response)
		{
			//nodeAAA#aaa#node$nodeBBB#bbb#node$nodeCCC#ccc#node$nodeFFF#fff#actuator$nodeHFHFH#hh#actuator$nodeQQQ#qqq#server
			//=#eq$<#lt$>#gt$≥#gq$≤#lq$≠#ne$pwm#pwm$dot#dot$fade#fade
			operatorNames=response.split('@');
			
			
			//alert(operatorNames[0]);
			//alert(operatorNames[1]);
			
			var nNodes=0;
			// list of id, names and type of each node
			var nameId=operatorNames[0].split('$');
			var count=nameId.length;
			//alert(count);
				
			//for each node
			for(i=0;i<count;i++)
			{
				var temp=nameId[i].split('#');
				var name=temp[0];
				var id=temp[1];
				var kind=temp[2];
							
				listNodeIds[i]=id;
				//alert(listNodeIds[i]+'  i: '+i);
				listNodeNames[i]=name;
				//alert(listNodeNames[i]);
				listNodeKinds[i]=kind;
			}
				
			nNodes= listNodeIds.length;
	
			//aaa:>:0@then@#fff#ddd#226#02:03_04:05_3#aaa@aa.it#aaa#bbb
			
			var string = $("#param").text();
			//alert(string);
			var parameters=string.split('#');
			
			var commandParameter=parameters[0];
			var idParameter=parameters[1];
			var nameParameter=parameters[2];
			var commandIdParameter=parameters[3];
			var validityParameter=parameters[4];
			var alarmParameter=parameters[5];
			var alarmStringParameter=parameters[6];
			var alarmClearedStringParameter=parameters[7];
			var holdStringParameter=parameters[8];
			var holdActuationStringParameter=parameters[9];
			var parameterCopy=parameters[10];
			
			//alert(parameters[0]);
			//alert(alarmClearedStringParameter);
			
			commandId=commandIdParameter;
			//alert('id of the command to edit: '+commandId);
			
			// if parameters were passed
			if(string != "")
			{
								
				//alert("editing command:  "+string);
				
				var temp=commandParameter.split('@then@');
				
				if(temp[0]!="")
				{
				
					var allConditions=temp[0];
					//alert("conditions:  "+allConditions);
					
					
					var conditions=allConditions.split('£');
					var conditionCount=conditions.length;
					
					for(i=0;i<conditionCount;i++)
					{
						//alert("condition:  "+i);
						var parts= conditions[i].split(':');
						
						var nodeId=parts[0];
						//alert("nodeId:  "+nodeId);
						
						// keep track of the current node id
						var id=nodeId;
						
						//if(i==0)
						//{
							//alert("aa");
							// var tempSplit = nodeId.split('-');
							// alert(tempSplit);
							// alert(tempSplit[0]);
							// nodeIdDrop=tempSplit[0].replace(" ","");
							
							//var string10 = $("#param2").text();
							//var temp10= string10.split("#");
							//var kind10= temp10[0];
						    //var nodeId10=temp10[1];
							//listActuatorsAndNodes(nodeId10,kind10);
						//} 
						
						// replace the ids received as parameter with the matching names
						
						var found=0;
						for(j=0;j<nNodes && found==0;j++)
						{
							var tempSplit = nodeId.split('-');
							//alert(nodeId);
							nodeIdTemp=tempSplit[0];
							//alert('idnode:'+nodeId+' idList[i]:'+listNodeIds[j]);
							if(nodeIdTemp==(' '+listNodeIds[j]))
							{
								nodeId=listNodeNames[j]+'-'+tempSplit[1];
								
								//alert(tempSplit[1]);
								//alert('idnode:'+nodeId+'   listTypes[J]:'+listNodeKinds[j]);
								
								if(listNodeKinds[j]=='actuator')
								{
									$('#divElement1Row'+globalRow).addClass('small-box bg-red-gradient');

								}
								
								found=1;
								
							}
						}
						
						
						var operator=parts[1];
						//alert("operator:  "+operator);
						
						var val=parts[2];
						//alert("value:  "+val);
						
						
						var operators5=operatorNames[1].split('$');
						//alert(operatorNames[1]);
						//alert(operators5);
						var num5=operators5.length;
						var valOperator5="";
						//alert(count);
							
						//for each operator (function) get its associated code
						for(y=0;y<num5;y++)
						{
							temp5=operators5[y].split('^');
							label5=temp5[0];
							val5=temp5[1];
							label5=$('<div/>').html(label5).text();
							//alert(label5);
							if(label5==operator)
							{
								//alert(label5+" "+operator);
								valOperator5=val5;
							}
						}
						
    					var divNod='<center><h4 style="color:black;">Name: &nbsp;'+nodeId+'</h4></center>';
						var divOp='<center><h4 style="color:black;">'+operator+'</h4></center>';
						
						nodesDivContent[globalRow]=nodeId;
						operatorDivContent[globalRow]=operator;
						operatorDivContentVal[globalRow]=valOperator5;
						
						// assign the node id to the name attribute
						$('#divElement1Row'+globalRow).attr('name',id);
										
			
						$('#divElement1Row'+globalRow).empty();
						$('#divElement1Row'+globalRow).append(divNod);
						
						$('#divOperator'+globalRow).empty();
						$('#divOperator'+globalRow).append(divOp);
						
						// recreate the column so that the knob works
						$('#divElement3Row'+globalRow).replaceWith('<div id="divElement3Row'+globalRow+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+globalRow+'" type="text" class="knob" value="'+val+'" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
						
						
						divOpacity();

					}//end for
					
					$('#toogleList').bootstrapToggle('on');
				}
				
				// if there are actuators
				if(temp[1]!="")
				{
					var actuation=temp[1];
					
					var parts2= actuation.split(':');
						
					var nodeId2=parts2[0];
					
					
					// replace the actuator id with its name for display
					var found=0;
					
					for(j=0;j< nNodes && found==0;j++)
					{
						//alert('idnode:'+nodeId+' idList[i]:'+listNodeIds[j]);
						tempSplit = nodeId2.split('-');
					    nodeId2Temp=tempSplit[0];
						if(nodeId2Temp==(' '+listNodeIds[j]))
						{
							nodeId2=listNodeNames[j]+'-'+tempSplit[1];
							found=1;
						}
					}

					
					var operator2=parts2[1];

					var val2=parts2[2];
					
					

					valOperator5="";
					//alert(count);
						
					//get the code associated with the operator
					for(y=0;y<num5;y++)
					{
						temp5=operators5[y].split('^');
						label5=temp5[0];
						val5=temp5[1];
						label5=$('<div/>').html(label5).text();
						//alert(label5);
						if(label5==operator)
						{
							//alert(label5+" "+operator);
							valOperator5=val5;
						}
					}
					
					
					var divNodAtt='<center><h4 style="color:black;">Name: &nbsp;'+nodeId2+'</h4></center>';
					var divOpAtt='<center><h4 style="color:black;">'+operator2+'</h4></center>';
							
					ActuatorNodesDiv=nodeId2;
					ActuatorOperationsDiv=operator2;
					ActuatorOperationsValDiv=valOperator5;
						  
					//get the actuator id 
					actuatorId=idParameter;

					$('#divElement1Row9').empty();
					$('#divElement1Row9').append(divNodAtt);
					
					$('#divOperator9').empty();
					$('#divOperator9').append(divOpAtt);
					
					$('#divElement3Row'+9).replaceWith('<div id="divElement3Row'+9+'" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="input'+9+'" type="text" class="knob" value="'+val2+'" data-max="1000" data-width="55" data-height="55" data-fgcolor="red" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
					//startKnob();
					//$('#input'+9).val(val2);
					
					$('#toogleAction').bootstrapToggle('on');
					
				}
				
				//initialize the validity
				if(validityParameter!="")
				{
					//02:03_04:05__3
					var temp=validityParameter.split("__");
					
					var ora=temp[0];
					var temp2=ora.split("_");
				
					var startHour=temp2[0];
					var endHour=temp2[1];
					
					$('#startHour').val(startHour);
					$('#endHour').val(endHour);

					
					var dayList=temp[1];
					$("#weekCal").weekLine('setSelected',dayList);
					
					$('#toogleValidity').bootstrapToggle('on');
					
				}
				
				if(alarmParameter!="")
				{
					//aaa@aa.it
					$('#sendUsers').val(alarmParameter);
					$('#toggleAlarm').bootstrapToggle('on');

				}
				
				if(alarmStringParameter!="")
				{
					//aaa@aa.it
					$('#alarmTextField').val(alarmStringParameter);
					//$('#alarmTextField').val(alarmParameter);
					$('#toggleAlarm').bootstrapToggle('on');
				}
					
				if(alarmClearedStringParameter!="")
				{
					//aaa@aa.it
					$('#alarmClearedTextField').val(alarmClearedStringParameter);
					//$('#alarmTextField').val(alarmParameter);
					$('#toggleAlarm').bootstrapToggle('on');
				}
				
				if(holdStringParameter!="")
				{
					//aaa@aa.it
					
					$('#divElementMan').replaceWith('<div id="divElementMan" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="inputMan" type="text" class="knob" value="'+holdStringParameter+'" data-max="1000" data-width="55" data-height="55" data-fgcolor="#00c0ef" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');
					
				}
				
				if(holdActuationStringParameter!="")
				{
					//aaa@aa.it
					$('#divElementManAtt').replaceWith('<div id="divElementManAtt" style="display: inline; width: 90px; height: 90px;"><canvas width="50" height="50"></canvas><input id="inputManAtt" type="text" class="knob" value="'+holdActuationStringParameter+'" data-max="1000" data-width="55" data-height="55" data-fgcolor="red" style="width: 49px; height: 30px; position: absolute; vertical-align: middle; margin-top: 30px; border: 0px; font-weight: bold; font-style: normal; font-variant: normal; font-stretch: normal; font-size: 18px; line-height: normal; font-family: Arial; text-align: center; color: rgb(0, 192, 239); padding: 0px; -webkit-appearance: none; background: none;"></div>');;
					
				}
				
				if(parameterCopy=="no")
				{
				
					//initialize the command name
					$('#commandInput').val(nameParameter);
					
					//change the label of the save command button to edit command
					$('#btnSendCommand').empty();
					$('#btnSendCommand').append('<h4 id="editTitle">Edit command</h4>');
				
				}
				
			}
			// else a command is being added, do nothing
			
		startKnob();	
		}
						
	});
				
}

function listActuatorsAndNodes(nodeId,kind)
{
	//alert(nodeIdDrop);
	//alert(actuatorIdDrop);
	 $.post(
                              
							// creates the list of actuators and simple nodes, and makes them draggable
							
                            "server/query_addRules.php?fun=4&nodeId="+nodeId+"&kind="+kind, // The server URL
		
                            function(data) 
							{

								var d = data.split("+");
								
								$("#ul11").empty();
                                $("#ul11").append(d[0]);
								$("#ul33").empty();
                                $("#ul33").append(d[1]);
								
                                $('[id*="divNode"]').each(function(){
                                    $(this).draggable( 
                                        {
                                              cursor: 'move',
                                              helper: 'clone',
                                              appendTo: '#divElement1Row1',
                                              containment: 'window',
                                              scroll: true

                                              //containment: '#makeMeDroppable'

                                        } );
                                });
								
                                $('[id*="divActuator"]').each(function()
								{
									$(this).draggable( 
									{
										cursor: 'move',
										helper: 'clone',
										appendTo: '#divElement1Row1',
										containment: 'window',
										scroll: true
										//containment: '#makeMeDroppable'
								  
									} );
                                });
                            }
                        
                        );
	
} 

function listFunctions(kind)
{
	 $.post(
				"server/query_addRules.php?fun=7&kind="+kind, // The server URL
				
				function(data) 
				{
					//var d = data.split("^");
					 
					$("#ulop").empty();
                  
    				$("#ulop").append(data);
					//$("#ulop").append(d[1]);
					
					$('[id*="Operator"]').each
					(
							function()
							{
								$(this).draggable( 
								{
									  cursor: 'move',
									  helper: 'clone',
									  appendTo: '#divElement1Row1',
									  containment: 'window',
									  scroll: true

								} );
							}
					);
					
				}
			);
}



/*
$(window).on('load',function ()
{
  $("#divElement3Row5> canvas").remove();
});
*/