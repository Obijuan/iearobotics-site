# This file is auto-generated from the current state of the database. Instead of editing this file, 
# please use the migrations feature of Active Record to incrementally modify your database, and
# then regenerate this schema definition.
#
# Note that this schema.rb definition is the authoritative source for your database schema. If you need
# to create the application database on another system, you should be using db:schema:load, not running
# all the migrations from scratch. The latter is a flawed and unsustainable approach (the more migrations
# you'll amass, the slower it'll run and the greater likelihood for issues).
#
# It's strongly recommended to check this file into your version control system.

ActiveRecord::Schema.define(:version => 20100218121525) do

  create_table "aulas", :force => true do |t|
    t.integer  "numero"
    t.string   "edificio"
    t.integer  "aforo"
    t.text     "descripcion"
    t.datetime "created_at"
    t.datetime "updated_at"
  end

  create_table "reservas", :force => true do |t|
    t.integer  "aula_id"
    t.integer  "usuario_id"
    t.string   "profesor"
    t.string   "asignatura"
    t.datetime "fecha"
    t.time     "hora_fin"
    t.boolean  "repeticion"
    t.date     "fecha_fin"
    t.boolean  "definitivo"
    t.integer  "idrepeticiones"
    t.datetime "created_at"
    t.datetime "updated_at"
  end

  create_table "sessions", :force => true do |t|
    t.string   "session_id", :null => false
    t.text     "data"
    t.datetime "created_at"
    t.datetime "updated_at"
  end

  add_index "sessions", ["session_id"], :name => "index_sessions_on_session_id"
  add_index "sessions", ["updated_at"], :name => "index_sessions_on_updated_at"

  create_table "usuarios", :force => true do |t|
    t.string   "nick"
    t.string   "hashed_password"
    t.string   "salt"
    t.string   "nombre"
    t.string   "apellidos"
    t.string   "tipo_usuario"
    t.boolean  "autorizado"
    t.datetime "created_at"
    t.datetime "updated_at"
  end

end
