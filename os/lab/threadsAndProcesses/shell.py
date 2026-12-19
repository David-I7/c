import sys
import os


class Command:
  def __init__(self):
    self.args: list[str|Command] | None = None
    self.executable: str | None = None
    
  def add_arg(self,arg):
    if self.args == None:
      self.args = [arg]
      return
    self.args.append(arg)
    
  def execute(self)->str:
    if self.executable == None:
      if self.args is not None and isinstance(self.args[0],Command):
        return self.args[0].execute()
      
      return ""
    
    args:list[str] = [self.executable]
    
    if self.args is not None:
       for arg in self.args:
          if isinstance(arg,str):
            args.append(arg)
          else:
            args.append(arg.execute())
    
    read_fd, write_fd = os.pipe()
    pid = os.fork()

    if pid == 0:
        # Child
        os.close(read_fd)

        os.dup2(write_fd, 1)
        os.close(write_fd)

        try:
            os.execvp(self.executable, args)
        except OSError:
            os._exit(127)

    else:
        os.close(write_fd)
        output = bytearray()
        while True:
            chunk = os.read(read_fd, 4096)
            if not chunk:
                break

            output.extend(chunk)

        os.close(read_fd)
        os.waitpid(pid, 0)
        return output.decode().replace('\n', '')
   
class CommandOrError:
  def __init__(self,command:Command|None,error_message:str|None):
    if command == None and error_message == None:
      raise Exception("Invalid state")
    self.command = command
    self.error_message = error_message
  
  def is_error(self):
    return self.error_message != None
  
  def get_error_message(self):
    return self.error_message
  
  def is_command(self):
    return self.command != None
  
  def get_command(self):
    return self.command
   
def create_command(cli:str):
  #ex: echo abc def (echo 123 456 (pwd) 789)  
  index = 0
  commands = [Command()]
  
  while index < len(cli):
    word = ""
    while True:
      char = cli[index]
      index+=1
      if not char.isspace() and not char == '(' and not char == ')' :
        word += char
      elif char.isspace():
        break
      elif char == '(':
        if len(word) != 0:
          mesaj = "Comanda invalida: cuvintele comenzilor nu pot contine caracterele '(' si ')'"
          return CommandOrError(None, mesaj)
        commands.append(Command())
      else:
        if word != "":
          index -=1
          break
        
        if len(commands) <= 1:
          mesaj = "Comanda invalida: comanda contine mai multe parenteze de inchidere decat de deschidere. Index: " + str(index -1)
          return CommandOrError(None,mesaj)
        parent = commands[-2]
        child = commands.pop()
        if parent.executable == None:
          if parent.args is not None:
            return CommandOrError(None, "Comanda invalida: o grupare poate avea doar o singura alta grupare daca nu specifica un executabil")
        parent.add_arg(child)
      
      if index == len(cli):
        break
        
          
    if len(word) > 0:
      current = commands[-1]
      if current.executable == None:
        current.executable = word
      else: current.add_arg(word)
        
  return CommandOrError(commands[0],None) if len(commands) == 1 else CommandOrError(None,"Comanda invalida: comanda contine mai multe parenteze de deschidere decat de inchidere. Index: " + str(len(cli)))
        
      
def my_shell(argc:int,argv:list[str]):
  
  while True:
    print(">>",end=" ")
    cli = input()
    
    if len(cli) == 0:
      continue    
    else:
      res = create_command(cli)
    
      
    if (res.is_error()):
      print(res.error_message)
    elif res.command.executable == "exit":
      print("Goodbye!")
      return
    else:
      print(res.command.execute())
    
  
if __name__ == "__main__":
    my_shell(len(sys.argv),sys.argv)