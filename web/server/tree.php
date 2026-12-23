<?php require_once __DIR__ . "/auth.php"; ?>
<!DOCTYPE html>
<!--
To change this license header, choose License Headers in Project Properties.
To change this template file, choose Tools | Templates
and open the template in the editor.
-->
<html>
    <head>
        <meta charset="UTF-8">
        <title></title>
        <link rel="stylesheet" href="css/node_tree.css">
        <link rel="stylesheet" href="css/overlay.css">
        <script src="js/node_tree.js"></script>
        
    </head>
    <body>
	
        <style type="text/css">
		
			div.align { float:left; margin:5px; }
			div.tool:before { content: "Node management: "; float:left; margin-right:5px; margin-top:8px;}
		
		</style> 
		
        <section class="content">
     
				<div class="row">
             
						<!----------------------------------------------------->
					<div class="box box-info">
                                            <div class="box-header bg-info">
                                                <i class='fa fa-gear'></i><h3 class="box-title">&nbsp Manage tree</h3>
                                            </div>
                                            <div class="box-body"> 
                                            <div id="form"></div>
        <div class="node-tree-toolbar tool">
            <div class="view align"><button class="btn btn-info btn-flat btn-sm disabled"><span class="glyphicon glyphicon-eye-open"></span></button></div>
            <div class="edit align"><button class="btn btn-flat btn-sm btn-primary disabled"><span class="glyphicon glyphicon-edit"></span></button></div>
            <div class="remove align"><button class="btn btn-flat btn-sm btn-danger disabled"><span class="glyphicon glyphicon-remove"></span></button></div> 
			<div class="addRules align"><button class="btn btn-sm btn-flat bg-green-gradient disabled"><span class="ion-ios-loop"></span></button></div>


		<!--<div class="expand align"><button class="btn btn-default btn-sm"><span class="glyphicon glyphicon-collapse-down"></span></button></div>
            <div class="collapse align"><button class="btn btn-default btn-sm"><span class="glyphicon glyphicon-collapse-up"></span></button></div>
            --><div class="expandAll align"><button class="btn btn-default btn-flat btn-sm"><span>Expand nodes</span></button></div> 
            <div class="collapseAll align"><button class="btn btn-default btn-flat btn-sm"><span>Collapse nodes</span></button></div> 
        </div>
                                            </div></div>
                                </div>                          
       
        <div class="row">
             
						<!----------------------------------------------------->
					<div class="box box-success">
                                            <div class="box-header bg-success">
                                            <i class='fa fa-sitemap'></i><h3 class="box-title">&nbsp Tree</h3>
                                            </div>
                                 <div class="box-body">           
        <div class="tree" style="clear:left"></div>
        </div>
        </section>
        <!--<div class='node-tree'><ul id="tree"></ul></div>-->

        <div class="overlay" id="overlay" style="display:none;"></div>    
      <div class="overlay2" id="box" style="top:20%">        
         <div class="box box-primary">               
               <div class="box-header">
					<h2 class="box-title">Edit node</h2>
				</div>
					<div class="box-body">
						<form role="form">
								<!-- text input -->
								<div class="form-group">
									  <label for="code">ID:</label>
									  <input type="text" class="form-control" id="codeCompOverlay" disabled name="code" />
									  <span id = "error_code"></span>
								</div>     
								<!-- text input -->
								<div class="form-group">
									  <label for="nameComp">Name:</label>
									  <input type="text" class="form-control" id="nameCompOverlay" name="nameComp" />
									  <span id = "error_nameComp"></span>
								</div>   
							<!-- text input -->
								<div class="form-group">
								      <label for="cod">Optimal frequency:</label>
								      <input type="text" class="form-control" id="codCompOverlay" name="cod" />
							          <span id = "error_e"></span>
								</div>  
								<div class="form-group">
								      <label for="cod">Latitude:</label>
								      <input type="text" class="form-control" id="codLatOverlay" name="lat" />
							          <span id = "error_e"></span>
								</div>   
								<div class="form-group">
								      <label for="cod">Longitude:</label>
								      <input type="text" class="form-control" id="codLongOverlay" name="long" />
							          <span id = "error_e"></span>
								</div>                     
							
							   <div class="box-footer">
									<P ALIGN=Center><button type="button" id="confirmEdit" class="btn btn-primary btn-flat">Confirm</button>
									</P>
							  </div>
						</form>
                    </div> <!--box body-->
       <hr />   
        <p class="closeOverlay">X</p>  
             
</div>  <!--end of box-->
      </div>
        
        <script>
         
        $(document).ready(function() {
            
            tree();

            //$(document).find('.node-tree-toolbar').append('<div class="edit"><button class="btn btn-default btn-sm btn-primary disabled"><span class="glyphicon glyphicon-edit"></span></button></div> ');
            //edit overlay function
            $(document).on('click', '.node-tree-toolbar .edit > button',
			function(e)
			{
            
            $('#overlay').fadeIn('fast');

            $('.overlay2').fadeIn('slow');
            var type = $(document).find('li.li_selected').attr("id");
			var name = $(document).find('li.li_selected > span > a').text();    
					
			var classTree = type.split(" "); //split separates a string on the given separator and creates an array with all the parts
            // alert(classTree[1]);
            $('#nameCompOverlay').val(name.trim());
            $('#codCompOverlay').val(classTree[1]);
            $('#codeCompOverlay').val(classTree[0]);
		$('#codLatOverlay').val(classTree[2]);
$('#codLongOverlay').val(classTree[3]);
            //document.write($(document).find('li.li_selected > input:hidden.namePanelHidden').val());
            
            });

			//function to edit the forms in the edit overlay and save them to the db
		    $('.overlay2').on("click", "#confirmEdit", function(){
		        //variables for the values entered in the edit overlay forms
		       var nameOverlayComp = $('#nameCompOverlay').val();
		       var nameOvReplace = nameOverlayComp;
		       var codOverlayComp = $('#codCompOverlay').val();
			 var latOverlayComp = $('#codLatOverlay').val();
			var longOverlayComp = $('#codLongOverlay').val();
                       var id = $('#codeCompOverlay').val();
		       var codOvReplace = codOverlayComp;
		       var jsonEdit = {"id" : id, "name" : nameOvReplace, "freq" : codOvReplace, "type" : "modify", "lat" : latOverlayComp , "long": longOverlayComp  }; //create the json object
		        send_formEdit(jsonEdit);  
		       $('#overlay').fadeOut('fast');
                    $('#box').hide();
                    //$('#boxLighting').hide();
                    //$('#overlay').fadeOut('fast');
                    $('.overlay2').hide();
		    });
                    
                    $(".closeOverlay").click(
                    function(){
                    $('#overlay').fadeOut('fast');
                    $('#box').hide();
                    //$('#boxLighting').hide();
                    //$('#overlay').fadeOut('fast');
                    $('.overlay2').hide();
                    //$('#overlay').fadeOut('fast');
                    //$('.overlay3').hide();
                    
                    });

                    //emergency close
                    $("#overlay").click(
                    function(){
                    $(this).fadeOut('fast');
                    $('#box').hide();
                    //$('#boxLighting').hide();
                     $('.overlay2').hide();
                    
                     //$('.overlay3').hide();
                    });

		    function send_formEdit(jsonObject){
		        $.post(
		                 "server/dbOperations.php", // The server URL
		                 jsonObject, // Data you want to pass to the server.
		                 function(){
		                    
                                     tree();
		                 }
		                 //show // The function to call on completion.
		              );    
		        }

            //repeat the check for new nodes every given number of milliseconds
            setInterval(refresh_div,5000);
        
            //refresh button
            $(document).find('#form').append('<div class="refresh">Update tree: <button class="btn btn-default btn-flat"><span class="glyphicon glyphicon-refresh"></span></button></div> </br>');
            //refresh function
            $(document).find('.refresh > button').attr('title', 'Refresh tree').click(
				function () 
				{//$(document).find('.node-tree-toolbar .refresh > button').attr('title', 'Refresh tree').click(function () {
            
                //location.reload();
                //.fadeOut("slow");
                $(".newDIV").hide();//$(".newDIV").remove();
                $('.node-tree-toolbar .view > button').addClass('disabled');
				$('.node-tree-toolbar .edit > button').addClass('disabled');
				$('.node-tree-toolbar .remove > button').addClass('disabled');
				$('.node-tree-toolbar .addRules > button').addClass('disabled');
                tree();
            
				});
            
			
			/*++++si+++++*/
			
            //view button function (shows the details of a node or a probe)
            $(document).on("click", ".view", 
			
				function()
				{	
				    
					var type = $(document).find('li.li_selected').attr("id");
			   
					var classTree = type.split(" "); //split separates a string on the given separator and creates an array with all the parts
					// alert(classTree[1]);
					var id = classTree[0];
					var port = classTree[1];
					
					probeDetails(id,port);
					
				}
			);
			
			/*++++si+++++*/
			$(document).on("click", ".addRules", 
			
				function()
				{
					
					
					var type = $(document).find('li.li_selected').attr("id");

					var classTree = type.split(" "); 
					// alert(classTree[1]);
					var id = classTree[0];
					var port = classTree[1];
					var name = $(document).find('li.li_selected > span > a').text();
					var kind;
					
					// a rule can only be added on a node or on an aggregator
					if(!$(document).find('li.li_selected').is('[class*="port"]') && !$(document).find('li.li_selected').is('[class*="nodeV"]') && !$(document).find('li.li_selected').is('[class*="server"]'))
					{

						if($(document).find('li.li_selected').is('[class*="aggregator"]'))
							kind="aggregator";
						if($(document).find('li.li_selected').is('[class*="node"]'))
							kind="node";
					
						window.open("addRules.php?videoNodeId="+id+"&kind="+kind+"&name="+encodeURIComponent(name));
					}
					


				}
			);
			
			
			/*++++si+++++*/
			function probeDetails(id,port)
			{

		
				$.ajax({			
						url:"server/query_probe_details.php?fun=4&id="+id,
						success: 
						function(response)
						{
							// if the selected node is a probe
							if($(document).find('li.li_selected').is('[class*="port"]'))// || $(document).find('li.li_selected').is('[class*="nodeV"]')
							{
								// if the parent is a node
								//if(response.indexOf("node")>-1)
								//{
									//alert("nodeV:"+response);
									window.open("probeDetails.php?id="+id+"&port="+port,"_self");
								//}
								/*else
								{
									alert("nodeNonV:"+response);
									window.open("videoProbeDetails.php?id="+id+"&port="+port,"_self");
								}*/
							}
							else
							{
								if($(document).find('li.li_selected').is('[class*="nodeV"]'))
								{
									
									//alert("nodeNonV:"+response);
									window.open("videoProbeDetails.php?id="+id+"&port="+port,"_self");
									
								}
								else
								{
									 // if it is a node 
									 window.open("nodeDetails.php?id=" + id, "_self");
								}
							
							}
							
	
						}
						
				});
				
            }
			   
			   
			   
			   
  
               $(document).on("click", "#agg", function(){
               
                //query that updates is_new from 1 to 0
                $(".newDIV").remove();
                
               });
                
               $(document).on("click", "#remove", function(){
               
                //query that deletes nodes with value 1
               $(".newDIV").remove();
               });

               
           
            $(".tree").append("<div class='newDIV alert alert-warning alert-dismissable' style='float:right; min-width: 300px;'></div>");
            $(".newDIV").hide();
        });
        
        //alert to notify new nodes in the db
            function refresh_div() {
                
                var js = {"type" : "update"};
                
                send_form(js);
            };
            
            function send_form(jsonObject){
                    $.post(
                      "server/dbOperations.php", // The server URL
                       jsonObject, // Data you want to pass to the server.
                       show // The function to call on completion.
                    );
                    };
            
    
            function show(data) {
                //alert(json);
                if(data !== 0){
                    //alert(data);
                        if($(".newDIV").length <= 0){
                            if(data > 1){    
                         //$("#result").html(data);
                         /*$(".tree").append("<div style='float:right; min-width: 300px;' class='newDIV alert alert-warning alert-dismissable'> \n\
                     <h4><i class='icon fa fa-warning'></i> Warning!</h4>\n\
                      New nodes: "+data+" in the network</div>");*/
                        $(".newDIV").show();
                            $(".newDIV").html("<h4><i class='icon fa fa-warning'></i> Warning!</h4>\n\
                      New n."+data+" nodes in the network");
                             
                            }else if(data == 1){
                                 /*$(".tree").append("<div style='float:right; min-width: 300px;' class='newDIV alert alert-warning alert-dismissable'> \n\
                     <h4><i class='icon fa fa-warning'></i> Warning!</h4>\n\
                      New node in the network</div>");*/
                      $(".newDIV").show();
                            $(".newDIV").html("<h4><i class='icon fa fa-warning'></i> Warning!</h4>\n\
                      New node in the network");
                                }
                        }else{
                        if(data > 1){
                            $(".newDIV").show();
                            $(".newDIV").html("<h4><i class='icon fa fa-warning'></i> Warning!</h4>\n\
                      New n."+data+" nodes in the network");
                            }else if(data == 1){
                                $(".newDIV").show();
                                $(".newDIV").html("<h4><i class='icon fa fa-warning'></i> Warning!</h4>\n\
                      New node in the network");
                                }
                        }
                        }
            
            }
            
            //$("#form > div.refresh").append('<div class="node-tree-toolbar">Node management: </div> ');
            
            function tree(){
            
                    $(".node-tree").remove();
            
                    $.post(
                      "server/build_tree.php", // The server URL
                       function(data) {
                           
                           $(".tree").append(data);
                           
                           nodeTreeSetup($('.node-tree'));
                        }
                    );
                    };
            
            
    </script>
        
    </body>
</html>
 


