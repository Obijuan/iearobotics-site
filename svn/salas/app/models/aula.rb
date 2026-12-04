class Aula < ActiveRecord::Base
	has_many :reservas, :dependent => :destroy
	validates_presence_of :numero, :edificio, :aforo
	validates_uniqueness_of :numero, :scope => "edificio"
	
end
