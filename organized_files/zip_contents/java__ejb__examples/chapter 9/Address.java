

public class Address implements java.io.Serializable{

    public String street;
    public String city;
    public String state;
    public String zip;

    public Address(String str, String cty, String st, String zp){
        street = str;
        city = cty;
        state = st;
        zip = zp;
    }
    public String getStreet() {return street;}
    public String getCity() {return city;}
    public String getState() {return state;}
    public String getZip() {return zip;}
}
