define miniskybot_sonar ranger(

	scount 4
	spose[0] [0.022 0.067  72]
	spose[1] [0.0715 0  0]
	spose[2] [0.022 -0.067  288]
	spose[3] [-0.0715 0  180]
	
	sview [0.02 2 45]
	ssize [0.045 0.15]
	
)

define miniskybot_irl ranger(

	scount 5
	spose[0] [0.065 0.047  36]
	spose[1] [0.0805 0  0]
	spose[2] [0.065 -0.047  316]
	spose[3] [-0.065 -0.047  210]
	spose[4] [-0.065 0.047  144]
	
	sview [0.10 0.8 8]
	ssize [0.045 0.007]
)

define miniskybot_irs ranger(

	scount 2
	spose[0] [0.0255 0.076 72]
	spose[1] [0.0255 -0.076  288]
	
	sview [0.03 0.3 8]
	ssize [0.045 0.007]
)


define miniskybot position(

	size [0.150 0.143 0.01]
	origin [0 0 0 0]
	
	gui_nose 1

	
	polygons 1
	  polygon[0].points 10
	  polygon[0].point[0] [-0.0225 -0.0715]
	  polygon[0].point[1] [0.0225 -0.0715]
	  polygon[0].point[2] [0.0605 -0.044]
	  polygon[0].point[3] [0.0755 0]
	  polygon[0].point[4] [0.0605 0.044]
	  polygon[0].point[5] [0.0225 0.0715]
	  polygon[0].point[6] [-0.0225 0.0715]
	  polygon[0].point[7] [-0.0605 0.044]
	  polygon[0].point[8] [-0.0755 0]
	  polygon[0].point[9] [-0.0605 -0.044]

	drive "diff"

	offset [ 0.0	0.0 ]
	miniskybot_sonar()
	miniskybot_irl()
	miniskybot_irs()
)


		
