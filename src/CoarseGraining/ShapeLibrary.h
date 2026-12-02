
enum class Shapes {Dirac, Sphere, Ellipsoid, Superquadric} ; 


class LibShape {
public: 
  LibShape(struct Data *dat) : data(dat) {}
  virtual double weight(int id, const std::array<double,3> & sample) = 0  ; 
  virtual double angulardistance (int id, Eigen::Quaterniond const & orient) 
  {
    const Eigen::Vector3d& bodyAxis = Eigen::Vector3d::UnitZ() ; 
    Eigen::Quaternion<double> q(data->orient[0][id], data->orient[1][id], data->orient[2][id], data->orient[3][id]) ;
    Eigen::Vector3d u1 = q * bodyAxis;
    Eigen::Vector3d u2 = orient * bodyAxis;
    double c = std::abs(u1.dot(u2));
    c = std::clamp(c, 0.0, 1.0);
    return std::acos(c);   // [0, pi/2]
  }
  virtual double cutoff() {return 0. ; }
  virtual double volume(int id) {return 0. ; }
  
  struct Data * data ;
  std::string name ; 
  virtual void disp_name() {printf("o> %s\n", name.c_str()) ; }
} ; 


class LibShapeDirac: public LibShape {
public:
  LibShapeDirac(struct Data *dat) : LibShape(dat) { name="Dirac" ;}
  virtual double weight (int id, const std::array<double,3> & sample) {name="Dirac" ; return INFINITY ; } 
  virtual double cutoff() override {return 0. ; }
  virtual double volume(int id) {return 0. ; }
};

class LibShapeSphere: public LibShape {
public:
  LibShapeSphere(struct Data *dat) : LibShape(dat) { name="Sphere" ;}
  virtual double weight (int id, const std::array<double,3> & spt) 
  {
    if (pow(spt[0]-data->pos[0][id],2)+
        pow(spt[1]-data->pos[1][id],2)+
        pow(spt[2]-data->pos[2][id],2) < data->radius[id]*data->radius[id])
      return 1./volume(id) ; 
    return 0 ;     
  } 
  virtual double cutoff() override 
  {        
    double maxr=0 ;
    if (data->N==0) {printf("ERROR: the radii should be available to obtain the cutoff") ; return 1. ; }
    for (int i=0 ; i<data->N ; i++)
      if (maxr<data->radius[i])
        maxr=data->radius[i] ;
    return maxr ;
  }
  virtual double volume(int id) {return 4./3.*M_PI*pow(data->radius[id],3)  ; }
};

class LibShapeEllipsoid: public LibShape {
public:
  LibShapeEllipsoid(struct Data *dat) : LibShape(dat) { name="Ellipsoid";}
  virtual double weight (int id, const std::array<double,3> & spt) 
  {
    Eigen::Quaternion<double> q(data->orient[0][id], data->orient[1][id], data->orient[2][id], data->orient[3][id]) ; 
    Eigen::Vector3d x = {spt[0]-data->pos[0][id], spt[1]-data->pos[1][id], spt[2]-data->pos[2][id]} ; 
    auto xlocal=q.conjugate()*x ;
    
    if (pow(xlocal[0]/data->superquadric[0][id], 2)+
        pow(xlocal[1]/data->superquadric[1][id], 2)+    
        pow(xlocal[2]/data->superquadric[2][id], 2) < 1) 
      return 1/volume(id) ;
    return 0 ;     
  } ; 
  virtual double cutoff() override 
  {        
    double maxr=0 ;
    if (data->N==0) {printf("ERROR: the ellipsoid axes should be available to obtain the cutoff") ; return 1. ; }
    for (int i=0 ; i<data->N ; i++)
      for (int j=0 ; j<3 ; j++)
        if (maxr<data->superquadric[j][i])
          maxr=data->superquadric[j][i] ;
    return maxr ;
  }
  double volume(int id) override {return 4./3.*M_PI*data->superquadric[0][id]*data->superquadric[1][id]*data->superquadric[2][id]  ; }
} ; 

class LibShapeSuperquadric: public LibShape {
public:
  LibShapeSuperquadric(struct Data *dat) : LibShape(dat) { name="Superquadric";}
  virtual double weight (int id, const std::array<double,3> & spt) 
  {
    Eigen::Quaternion<double> q(data->orient[0][id], data->orient[1][id], data->orient[2][id], data->orient[3][id]) ; 
    Eigen::Vector3d x = {spt[0]-data->pos[0][id], spt[1]-data->pos[1][id], spt[2]-data->pos[2][id]} ; 
    auto xlocal=q.conjugate()*x ;
    
    if (pow(xlocal[0]/data->superquadric[0][id], data->superquadric[3][id])+
        pow(xlocal[1]/data->superquadric[1][id], data->superquadric[4][id])+    
        pow(xlocal[2]/data->superquadric[2][id], data->superquadric[5][id]) < 1) 
      return 1 ;
    return 0 ;     
  } ; 
  virtual double cutoff() override 
  {        
    double maxr=0 ;
    if (data->N==0) {printf("ERROR: the ellipsoid axes should be available to obtain the cutoff") ; return 1. ; }
    for (int i=0 ; i<data->N ; i++)
    {
      double corner = sqrt(pow(data->superquadric[0][i],2)+pow(data->superquadric[1][i],2)+pow(data->superquadric[2][i],2)) ;
      if (maxr<corner)
          maxr=corner ;
    }
    return maxr ;
  }
} ; 





