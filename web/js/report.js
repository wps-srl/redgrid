/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */
/* 
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */


$(document).ready(function ()
{



    $('#from').datepicker({
        format: "dd/mm/yyyy",
        language: "it",
        autoclose: true,
        endDate: Date()


    });

    $('#to').datepicker({
        format: "dd/mm/yyyy",
        language: "it",
        autoclose: true,
        endDate: Date()

    });

    $("#from").val("");
    $("#to").val("");


    $("#slctSearch").change(function () {

        $("#from").val("");
        $("#to").val("");
        if ($(this).val() == 'd') {
            $("#to").prop("disabled", false);
            $('#from').datepicker('remove');
            $('#from').datepicker({
                format: "dd/mm/yyyy",
                language: "it",
                autoclose: true,
                endDate: Date()

            });
        }

        if ($(this).val() == 'm') {
            $("#to").prop("disabled", true);
            $('#from').datepicker('remove');
            $('#from').datepicker({
                format: "mm/yyyy",
                language: "it",
                startView: 1,
                minViewMode: 1,
                autoclose: true,
                endDate: Date()

            });
        }

        if ($(this).val() == 'a') {
            $("#to").prop("disabled", true);
            $('#from').datepicker('remove');
            $('#from').datepicker({
                format: "yyyy",
                language: "it",
                startView: 2,
                minViewMode: 2,
                autoclose: true,
                endDate: Date()

            });
        }

        if ($(this).val() == 'i') {
            $("#to").prop("disabled", false);

            $('#from').datepicker('remove');
            $('#from').datepicker({
                format: "dd/mm/yyyy",
                language: "it",
                autoclose: true,
                endDate: Date()
            });
        }






    });

    $('input[name="optionsRadios"]').change(function () {

        var sel = $('input[name="optionsRadios"]:checked').val();
        $("#slctGroup").prop("disabled", true);
        $("#slctReading").prop("disabled", true);
        $('#slctGroup').val('none');
        $('#slctReading').val('none');
        if (sel == "consumption" || sel=="consumptionAll") {
            $("#slctData").empty();
            $("#slctData").append('<option value="all">All Groups</option>' +
                    '<option value="electricity">Electricity</option>' +
                    '<option value="gas">Gas</option>' +
                    '<option value="water">Water</option>');

        } else {
            $("#slctData").empty();
            $("#slctData").append('<option value="all">All Groups</option>' +
                    ' <option value="group">Single Group</option>' +
                    '<option value="reading">Single Reading</option>');
        }


    });

    $("#slctData").change(function () {

        var val = $(this).val();
        if (val == "group") {
            $("#slctGroup").prop("disabled", false);
            $("#slctReading").prop("disabled", true);
            $('#slctReading').val('none');
        }


        if (val == "all") {
            $("#slctGroup").prop("disabled", true);
            $("#slctReading").prop("disabled", true);
            $('#slctGroup').val('none');
            $('#slctReading').val('none');
        }

    });

 

     $("#slctGroup").change(function () {

        var val = $(this).val();
	 $("#slctReading").empty();
	 $("#slctReading").append("<option value='none'></option>");

     
 	if (val != "none") {
		$.each(reportReadings[val] || {}, function (port, name) {
			$("#slctReading").append($("<option>").val(port).text(name));
		});
            $("#slctReading").prop("disabled", false);

	}else
	   $("#slctReading").prop("disabled", true);



    });

    $("#report").click(function () {

        download();

    });


});


function download() {

    var reportType = $('input[name="optionsRadios"]:checked').val();
    var dateType = $('#slctSearch').val();

    var from = $('#from').val();
    var to = $('#to').val();

    if (dateType == 'd') {
        var arrayFrom = from.split("/");
        from = arrayFrom[2] + "-" + arrayFrom[1] + "-" + arrayFrom[0];
	to = arrayFrom[2] + "-" + arrayFrom[1] + "-" + arrayFrom[0];

    }

    if (dateType == 'm') {
        var arrayFrom = from.split("/");
        from = arrayFrom[1] + "-" + arrayFrom[0]+"-01";
	 to = arrayFrom[1] + "-" + arrayFrom[0] + "-31";

    }

    if (dateType == 'i') {
        var arrayFrom = from.split("/");
        from = arrayFrom[2] + "-" + arrayFrom[1] + "-" + arrayFrom[0];
        var arrayTo = to.split("/");
        to = arrayTo[2] + "-" + arrayTo[1] + "-" + arrayTo[0];
    }




    var searchType = $('#slctData').val();
    var group = $('#slctGroup').val();
    var reading = $('#slctReading').val();
    var reportFormat = $('#slctReportFormat').val();
    var fileName = $('#fileName').val();

    var params = {rType: reportType, dType: dateType, f: from, t: to, sType: searchType, group: group, reading: reading, rFormat: reportFormat, nFile: fileName};

    $.ajax({
        url: "server/query_report.php",
        data: params,
        method: "POST",
        success:
                function (data)
                {
                    window.location = data;
                },
        error:
                function (answer)
                {
                    alert(answer.responseText || "The report was not created");
                }
    });




}