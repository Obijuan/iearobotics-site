class AulasController < ApplicationController
	before_filter :autenticar_administrador
  # GET /aulas
  # GET /aulas.xml
  def index
    @aulas = Aula.find(:all)

    respond_to do |format|
      format.html # index.html.erb
      format.xml  { render :xml => @aulas }
    end
  end

  # GET /aulas/1
  # GET /aulas/1.xml
  def show
    @aula = Aula.find(params[:id])

    respond_to do |format|
      format.html # show.html.erb
      format.xml  { render :xml => @aula }
    end
  end

  # GET /aulas/new
  # GET /aulas/new.xml
  def new
    @aula = Aula.new

    respond_to do |format|
      format.html # new.html.erb
      format.xml  { render :xml => @aula }
    end
  end

  # GET /aulas/1/edit
  def edit
    @aula = Aula.find(params[:id])
  end

  # POST /aulas
  # POST /aulas.xml
  def create
    @aula = Aula.new(params[:aula])

    respond_to do |format|
      if @aula.save
        flash[:notice] = 'Aula was successfully created.'
        format.html { redirect_to(@aula) }
        format.xml  { render :xml => @aula, :status => :created, :location => @aula }
      else
        format.html { render :action => "new" }
        format.xml  { render :xml => @aula.errors, :status => :unprocessable_entity }
      end
    end
  end

  # PUT /aulas/1
  # PUT /aulas/1.xml
  def update
    @aula = Aula.find(params[:id])

    respond_to do |format|
      if @aula.update_attributes(params[:aula])
        flash[:notice] = 'Aula was successfully updated.'
        format.html { redirect_to(@aula) }
        format.xml  { head :ok }
      else
        format.html { render :action => "edit" }
        format.xml  { render :xml => @aula.errors, :status => :unprocessable_entity }
      end
    end
  end

  # DELETE /aulas/1
  # DELETE /aulas/1.xml
  def destroy
    @aula = Aula.find(params[:id])
    @aula.destroy

    respond_to do |format|
      format.html { redirect_to(aulas_url) }
      format.xml  { head :ok }
    end
  end
  
  protected
  	def autenticar_administrador
  		usuario = Usuario.find_by_id(session[:usuario_id])
  		if not usuario
  			session[:original_uri] = request.request_uri
  			flash[:notice] = "Inicie su sesion"
  			redirect_to :controller => 'admin', :action => 'login'
  		else
  			if not usuario.tipo_usuario == "administrador"
  				session[:original_uri] = request.request_uri
  				flash[:notice] = "No tiene los permisos necesarios"
	  			redirect_to(usuarios_url)
	  		end
	  	end 
  	end
end
