class ReservasController < ApplicationController
	
	before_filter :authorize, :except => [:index, :new, :create, :show, :mes_siguiente, :mes_anterior, :semana_siguiente, :semana_anterior, :new_periodica, :create_periodica] 
	
	def mes_siguiente
		@tiempo = find_tiempo
		@tiempo = @tiempo + (86400 * max_dia(@tiempo.day,@tiempo.month,@tiempo.year))
		session[:tiempo] = @tiempo
		@reserva = Reserva.find(:all)
		respond_to do |format|
      format.html {redirect_to(:action => :index)}
      format.xml  { render :xml => @reserva }
		end
	end
	
	def mes_anterior
		@tiempo = find_tiempo
		@tiempo = @tiempo - (86400 * max_dia(@tiempo.day,@tiempo.month,@tiempo.year))
		session[:tiempo] = @tiempo
		@reserva = Reserva.find(:all)
		respond_to do |format|
      format.html {redirect_to(:action => :index)}
      format.xml  { render :xml => @reserva }
		end
	end
	
	def semana_siguiente
		@tiempo = find_tiempo
		@tiempo = @tiempo + (86400 * 7)
		session[:tiempo] = @tiempo
		@reserva = Reserva.find(:all)
		respond_to do |format|
      format.html {redirect_to(:action => :index)}
      format.xml  { render :xml => @reserva }
		end
	end
	
	def semana_anterior
		@tiempo = find_tiempo
		@tiempo = @tiempo - (86400 * 7)
		session[:tiempo] = @tiempo
		@reserva = Reserva.find(:all)
		respond_to do |format|
      format.html {redirect_to(:action => :index)}
      format.xml  { render :xml => @reserva }
		end
	end
	
  # GET /reservas
  # GET /reservas.xml
  def index
    @tiempo = find_tiempo
    @inicio_semana = Time.gm(@tiempo.year,@tiempo.month,@tiempo.day,9,0,0)
    @inicio_semana = primer_dia_semana(@inicio_semana)
    @fin_semana = Time.gm(@tiempo.year,@tiempo.month,@tiempo.day,20,0,0)
    @fin_semana = ultimo_dia_semana(@fin_semana)
		@list_edificios = Aula.find(:all, :select => 'DISTINCT edificio,numero,id', :order => 'edificio,numero')
		
		respond_to do |format|
      format.html 
      format.xml  { render :xml => @reserva }
		end
  end

  # GET /reservas/1
  # GET /reservas/1.xml
  def show
    @reserva = Reserva.find(params[:id])

    respond_to do |format|
      format.html # show.html.erb
      format.xml  { render :xml => @reserva }
    end
  end

  # GET /reservas/new
  # GET /reservas/new.xml
  def new
    @reserva = Reserva.new
    
    @reserva.numero_aula = params[:aula]
    @reserva.edificio = params[:edificio]
    @reserva.fecha = params[:fecha]
    @reserva.hora_fin = params[:hora_fin]
    @reserva.repeticion = false

    @numero = Aula.find(:all, :select => 'DISTINCT numero').map {|u| [u.numero]}
    @edificio = Aula.find(:all, :select => 'DISTINCT edificio').map {|u| [u.edificio]}
    
    
    respond_to do |format|
      format.html # new.html.erb
      format.xml  { render :xml => @reserva}
    end
  end

  def new_periodica
    @reserva = Reserva.new
    
    @reserva.numero_aula = params[:aula]
    @reserva.edificio = params[:edificio]
    @reserva.fecha = params[:fecha]
    @reserva.hora_fin = params[:hora_fin]
    @reserva.repeticion = true

    @numero = Aula.find(:all, :select => 'DISTINCT numero').map {|u| [u.numero]}
    @edificio = Aula.find(:all, :select => 'DISTINCT edificio').map {|u| [u.edificio]}
    
    
    respond_to do |format|
      format.html # new.html.erb
      format.xml  { render :xml => @reserva}
    end
  end
  # GET /reservas/1/edit
  def edit
    @reserva = Reserva.find(params[:id])
    
    @reserva.numero_aula = recuperar_numero_aula(@reserva.aula_id)
    @reserva.edificio = recuperar_edificio(@reserva.aula_id)
    #@reserva.nombre_usuario = recuperar_nick_usuario(@reserva.usuario_id)
    
    @numero = Aula.find(:all, :select => 'DISTINCT numero').map {|u| [u.numero]}
    @edificio = Aula.find(:all, :select => 'DISTINCT edificio').map {|u| [u.edificio]}
  end

  # POST /reservas
  # POST /reservas.xml
  def create
    @reserva = Reserva.new(params[:reserva])
    
    @reserva.numero_aula = params[:numero_aula]
    @reserva.edificio = params[:edificio]
    @reserva.fecha = params[:inicio]
    @reserva.hora_fin = @reserva.fecha + 3600
    @reserva.fecha_fin = @reserva.fecha
    
 
	  @reserva.aula_id = identificar_aula(@reserva.numero_aula, @reserva.edificio)    
    @reserva.usuario_id = session[:usuario_id]
    
    @reserva.repeticion = false
		
		reser = Reserva.find_by_fecha(@reserva.fecha)
		
		@reserva.definitivo = (reser == nil)

  	@reserva.idrepeticiones = -1
    respond_to do |format|
	    if (@reserva.save)
        flash[:notice] = 'Reserva was successfully created.'
        format.html { redirect_to(:action => :index) }
        format.xml  { render :xml => @reserva, :status => :created, :location => @reserva }
      else
        format.html { render :action => "new" }
        format.xml  { render :xml => @reserva.errors, :status => :unprocessable_entity }
      end
    end
	end
	
	def create_periodica
		@reserva = Reserva.new(params[:reserva])
   
   	@reserva.numero_aula = params[:numero_aula]
    @reserva.edificio = params[:edificio]
    @reserva.fecha = params[:inicio]
    @reserva.hora_fin = @reserva.fecha + 3600
 
   	@reserva.aula_id = identificar_aula(@reserva.numero_aula, @reserva.edificio)    
   	@reserva.usuario_id = session[:usuario_id]
    	
		@reserva.repeticion = true
		
		reser = Reserva.find_by_fecha(@reserva.fecha)
		
		@reserva.definitivo = (reser == nil)
			
		respond_to do |format|
			if (@reserva.save)
	   	  flash[:notice] = 'Reserva was successfully created.'
	   	  format.html { redirect_to(:action => :index) }
	   	  format.xml  { render :xml => @reserva, :status => :created, :location => @reserva }
	   	else
	   	  format.html { render :action => "new_periodica" }
	   		format.xml  { render :xml => @reserva.errors, :status => :unprocessable_entity }
	   	end
		end
		
		@reserva.idrepeticiones = @reserva.id
		@reserva.save
		incrementar_semana()
	 	reservas_recurentes()
	end
	    
#	    puts "NUMERO MAXIMO DE DIAS DE UN MES: #{max_dia(@reserva.fecha.day,@reserva.fecha.month,@reserva.fecha.year)}"
#			puts "HOLA ESTO VALE EL DIA: #{@reserva.fecha.month}"


  # PUT /reservas/1
  # PUT /reservas/1.xml
  def update
    @reserva = Reserva.find(params[:id])
		

    respond_to do |format|
    	params[:reserva][:aula_id] = identificar_aula(params[:reserva][:numero_aula],params[:reserva][:edificio])
	    params[:reserva][:usuario_id] = identificar_usuario(params[:reserva][:nombre_usuario])
	    
      if @reserva.update_attributes(params[:reserva])
        flash[:notice] = 'Reserva was successfully updated.'
        format.html { redirect_to(:action => :index) }
        format.xml  { head :ok }
      else
        format.html { render :action => "edit" }
        format.xml  { render :xml => @reserva.errors, :status => :unprocessable_entity }
      end
    end
  end

  # DELETE /reservas/1
  # DELETE /reservas/1.xml
  def destroy
    @reserva = Reserva.find(params[:id])
    usuario = Usuario.find_by_id(session[:usuario_id])
		if (usuario.id == @reserva.usuario_id) or (usuario.tipo_usuario == "administrador") or (usuario.tipo_usuario == "supervisor") then
			@reserva.destroy

    	respond_to do |format|
      	format.html { redirect_to(:action => :index) }
      	format.xml  { head :ok }
    	end
    else
    	respond_to do |format|
    		flash[:notice] = "Su usuario no tiene los priviliegos para eliminar esta reserva"
  			format.html {redirect_to :action => 'index'}
  			format.xml
  		end
  	end
  end
  
  def destroy_all
 	  @reserva = Reserva.find(params[:id])
		usuario = Usuario.find_by_id(session[:usuario_id])
		if (usuario.id == @reserva.usuario_id) or (usuario.tipo_usuario == "administrador") or (usuario.tipo_usuario == "supervisor") then
			recurente = Reserva.find_all_by_idrepeticiones(@reserva.idrepeticiones)

			for @reserva in recurente
				@reserva.destroy
			end
	    respond_to do |format|
	      format.html { redirect_to(:action => :index) }
	      format.xml  { head :ok }
	    end
	  else
	  	flash[:notice] = "Su usuario no tiene los priviliegos para eliminar esta reserva"
  		redirect_to :action => 'index'
  	end
  end
  
  private
  
  	def identificar_aula(numero_aula,edificio)
  		# Obtiene el campo Aula_id de la aula seleccionada
    	aula = Aula.find(:first, :conditions => ["numero = ? and edificio = ?", numero_aula, edificio])
    	if aula == nil then
    		return nil
    	else
   			return aula.id
   		end
   	end

		def identificar_usuario(nombre_usuario)
			# Obtendo el ID del usuario registrado y lo almaceno en usuario_id
    	user = Usuario.find(:first, :conditions => ["nick = ?", nombre_usuario])
    	if user == nil then
    		return nil
    	else
   			return user.id
   		end
    end
    
    def recuperar_numero_aula(aula)
    	aula = Aula.find_by_id(aula)
    	return aula.numero
    end
    
    def recuperar_edificio(aula)
    	aula = Aula.find_by_id(aula)
    	return aula.edificio
    end
    
    def recuperar_nick_usuario(usuario)
    	user = Usuario.find_by_id(usuario)
    	if user
    		return user.nick
    	else
    		return "Anonimo"
    	end
    end
    
    def max_dia(dia,mes,anio)
    	case mes
				when 1,3,5,7,8,10,12
  				return 31
				when 4,6,9,11
  				return 30
				when 2
  				if anio_bisiesto(anio) then
						return 29
					else
						return 28
				end
			end
		end
	
		def anio_bisiesto(anio)
			return(((anio % 4)==0) and ((anio % 100) != 0) or ((anio % 400) == 0))
		end
		
		def incrementar_semana
			@reserva.fecha = @reserva.fecha + (86400 * 7)
		end
		
		def reservas_recurentes
			while ((@reserva.fecha<@reserva.fecha_fin))
				reser = Reserva.find_by_fecha(:first, @reserva.fecha)
				@reserva.definitivo = reser == nil
				
				@reserva = Reserva.new(:aula_id => @reserva.aula_id, :usuario_id => @reserva.usuario_id, :numero_aula => @reserva.numero_aula, :edificio => @reserva.edificio, :profesor => @reserva.profesor, :asignatura => @reserva.asignatura, :fecha => @reserva.fecha, :hora_fin => @reserva.hora_fin, :repeticion => @reserva.repeticion, :fecha_fin => @reserva.fecha_fin, :definitivo => @reserva.definitivo, :idrepeticiones => @reserva.idrepeticiones)
				@reserva.save
				incrementar_semana()
			end
		end
		
		def find_tiempo
			session[:tiempo] ||= Time.now
		end
		
		def primer_dia_semana(fecha)
			if "Mon" == fecha.strftime("%a") then
				@inicio_semana = fecha
			else
				primer_dia_semana(fecha-86400)
			end
		end
		
		def ultimo_dia_semana(fecha)
			if "Sun" == fecha.strftime("%a") then
				return fecha
			else
				return ultimo_dia_semana(fecha+86400)
			end
		end
		
		protected
  	def authorize
  		usuario = Usuario.find_by_id(session[:usuario_id])
  		if not usuario
  			session[:original_uri] = request.request_uri
  			flash[:notice] = "Inicie su sesion"
  			redirect_to :controller => 'admin', :action => 'login'
  		end
  	end
end
